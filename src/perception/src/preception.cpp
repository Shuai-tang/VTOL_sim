#include "../include/perception.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include <memory>

namespace
{
constexpr double kPi = 3.14159265358979323846;

bool endsWith(const std::string & value, const std::string & suffix)
{
    return value.size() >= suffix.size() &&
           value.compare(value.size() - suffix.size(), suffix.size(), suffix) == 0;
}

bool entityMatches(const std::string & name, const std::string & expected)
{
    const auto shortExpectedPos = expected.find_last_of(":/");
    const auto shortExpected =
        shortExpectedPos == std::string::npos ? expected : expected.substr(shortExpectedPos + 1);

    return name == expected ||
           name == shortExpected ||
           endsWith(name, "::" + expected) ||
           endsWith(name, "/" + expected) ||
           endsWith(name, "::" + shortExpected) ||
           endsWith(name, "/" + shortExpected);
}

PerceptionVector3 rotateByQuaternion(const PerceptionQuaternion & q, const PerceptionVector3 & v)
{
    const double tx = 2.0 * (q.y * v.z - q.z * v.y);
    const double ty = 2.0 * (q.z * v.x - q.x * v.z);
    const double tz = 2.0 * (q.x * v.y - q.y * v.x);

    return {
        v.x + q.w * tx + (q.y * tz - q.z * ty),
        v.y + q.w * ty + (q.z * tx - q.x * tz),
        v.z + q.w * tz + (q.x * ty - q.y * tx),
    };
}

PerceptionVector3 worldToCameraFrame(const PerceptionQuaternion & camera_q, const PerceptionVector3 & world_vec)
{
    const PerceptionQuaternion inv{-camera_q.x, -camera_q.y, -camera_q.z, camera_q.w};
    return rotateByQuaternion(inv, world_vec);
}

double unwrapAngle(double angle, double reference)
{
    double delta = angle - reference;
    while (delta > kPi) {
        angle -= 2.0 * kPi;
        delta = angle - reference;
    }
    while (delta < -kPi) {
        angle += 2.0 * kPi;
        delta = angle - reference;
    }
    return angle;
}
}  // namespace

Perception::Perception()
: rclcpp::Node("perception")
{
    world_name_ = declare_parameter<std::string>("world_name", "world_gudiance");
    camera_entity_ = declare_parameter<std::string>(
        "camera_entity", "px4_quadtailsitter_front_cam::front_camera_link");
    target_entity_ = declare_parameter<std::string>("target_entity", "guidance_target");
    publish_rate_hz_ = declare_parameter<double>("publish_rate_hz", 50.0);

    perception_pub_ = create_publisher<perception_pub::msg::PerceptionPub>("/perception", 10);

    const auto gazebo_pose_topic = "/world/" + world_name_ + "/pose/info";
    if (!gz_node_.Subscribe(gazebo_pose_topic, &Perception::onGazeboPoses, this)) {
        RCLCPP_ERROR(get_logger(), "Failed to subscribe Gazebo topic: %s", gazebo_pose_topic.c_str());
    } else {
        RCLCPP_INFO(get_logger(), "Subscribed Gazebo topic: %s", gazebo_pose_topic.c_str());
    }

    const auto period = std::chrono::duration<double>(1.0 / std::max(1.0, publish_rate_hz_));
    timer_ = create_wall_timer(
        std::chrono::duration_cast<std::chrono::nanoseconds>(period),
        std::bind(&Perception::publishPerception, this));
}

Perception::~Perception() = default;

void Perception::onGazeboPoses(const gz::msgs::Pose_V & msg)
{
    std::lock_guard<std::mutex> lock(pose_mutex_);

    for (const auto & pose_msg : msg.pose()) {
        if (!pose_msg.has_position() || !pose_msg.has_orientation()) {
            continue;
        }

        PerceptionPose pose;
        pose.position.x = pose_msg.position().x();
        pose.position.y = pose_msg.position().y();
        pose.position.z = pose_msg.position().z();
        pose.orientation.x = pose_msg.orientation().x();
        pose.orientation.y = pose_msg.orientation().y();
        pose.orientation.z = pose_msg.orientation().z();
        pose.orientation.w = pose_msg.orientation().w();

        const auto & name = pose_msg.name();
        if (entityMatches(name, camera_entity_)) {
            camera_pose_ = pose;
        } else if (entityMatches(name, target_entity_)) {
            target_pose_ = pose;
        }
    }
}

void Perception::publishPerception()
{
    std::optional<PerceptionPose> camera_pose;
    std::optional<PerceptionPose> target_pose;
    {
        std::lock_guard<std::mutex> lock(pose_mutex_);
        camera_pose = camera_pose_;
        target_pose = target_pose_;
    }

    if (!camera_pose || !target_pose) {
        RCLCPP_WARN_THROTTLE(
            get_logger(), *get_clock(), 2000,
            "Waiting for Gazebo poses: camera [%s], target [%s]",
            camera_entity_.c_str(), target_entity_.c_str());
        return;
    }

    const auto now = get_clock()->now();
    const PerceptionVector3 los_world{
        target_pose->position.x - camera_pose->position.x,
        target_pose->position.y - camera_pose->position.y,
        target_pose->position.z - camera_pose->position.z,
    };
    const double distance = std::sqrt(
        los_world.x * los_world.x + los_world.y * los_world.y + los_world.z * los_world.z);

    const auto los_camera = worldToCameraFrame(camera_pose->orientation, los_world);
    const double horizontal_range = std::hypot(los_camera.x, los_camera.y);
    const double angle_tangential = std::atan2(los_camera.y, los_camera.x);
    const double angle_normal = std::atan2(los_camera.z, horizontal_range);

    double angular_velocity_normal = 0.0;
    double angular_velocity_tangential = 0.0;
    if (last_stamp_) {
        const double dt = (now - *last_stamp_).seconds();
        if (dt > 1e-6) {
            const double unwrapped_normal = unwrapAngle(angle_normal, last_angle_normal_);
            const double unwrapped_tangential = unwrapAngle(angle_tangential, last_angle_tangential_);
            angular_velocity_normal = (unwrapped_normal - last_angle_normal_) / dt;
            angular_velocity_tangential = (unwrapped_tangential - last_angle_tangential_) / dt;
        }
    }

    perception_pub::msg::PerceptionPub out;
    out.header.stamp = now;
    out.header.frame_id = camera_entity_;
    out.distance = distance;
    out.angle_normal = angle_normal;
    out.angle_tangential = angle_tangential;
    out.angular_velocity_normal = angular_velocity_normal;
    out.angular_velocity_tangential = angular_velocity_tangential;
    perception_pub_->publish(out);

    last_stamp_ = now;
    last_angle_normal_ = angle_normal;
    last_angle_tangential_ = angle_tangential;
}

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Perception>());
    rclcpp::shutdown();
    return 0;
}
