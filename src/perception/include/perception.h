#ifndef PERCEPTION_H
#define PERCEPTION_H

#include <mutex>
#include <optional>
#include <string>

#include <gz/msgs10/gz/msgs/pose_v.pb.h>
#include <gz/transport13/gz/transport/Node.hh>
#include <rclcpp/rclcpp.hpp>

#include "perception_pub/msg/perception_pub.hpp"

struct PerceptionVector3
{
    double x{};
    double y{};
    double z{};
};

struct PerceptionQuaternion
{
    double x{};
    double y{};
    double z{};
    double w{1.0};
};

struct PerceptionPose
{
    PerceptionVector3 position;
    PerceptionQuaternion orientation;
};

class Perception : public rclcpp::Node
{
public:
    Perception();
    ~Perception();

private:
    void onGazeboPoses(const gz::msgs::Pose_V & msg);
    void publishPerception();

    std::string world_name_;
    std::string camera_entity_;
    std::string target_entity_;
    double publish_rate_hz_{50.0};

    gz::transport::Node gz_node_;
    rclcpp::Publisher<perception_pub::msg::PerceptionPub>::SharedPtr perception_pub_;
    rclcpp::TimerBase::SharedPtr timer_;

    std::mutex pose_mutex_;
    std::optional<PerceptionPose> camera_pose_;
    std::optional<PerceptionPose> target_pose_;
    std::optional<rclcpp::Time> last_stamp_;
    double last_angle_normal_{0.0};
    double last_angle_tangential_{0.0};
};

#endif