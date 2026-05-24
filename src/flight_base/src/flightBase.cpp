#include "filghtBase.h"

#include <functional>
#include <memory>

FlightBase::FlightBase() : Node("flight_base") {
    this->initParam();
    this->registerPub();
    this->registerCallback();
}

void FlightBase::initParam() {
    this->is_armed_ = true;
    this->is_offboard_mode_ = false;
    this->is_fixed_wing_mode_ = false;
}

void FlightBase::registerPub() {
    // 航路点发布   
    this->waypoint_pub_ = this->create_publisher<geometry_msgs::msg::PoseStamped>("/mavros/setpoint_position/local", 10);
}

void FlightBase::registerCallback() {
    // 感知订阅
    this->perception_sub_ = this->create_subscription<perception_pub::msg::PerceptionPub>(
        "/perception", 10, std::bind(&FlightBase::perceptionCB, this, std::placeholders::_1));

    // 本地位置订阅
    this->local_position_sub_ = this->create_subscription<geometry_msgs::msg::PoseStamped>(
        "/mavros/local_position/pose", 10, std::bind(&FlightBase::localPositionCB, this, std::placeholders::_1));

    // 状态订阅
    this->state_sub_ = this->create_subscription<mavros_msgs::msg::State>(
        "/mavros/state", 10, std::bind(&FlightBase::stateCB, this, std::placeholders::_1));

    // VTOL状态订阅
    this->transiton_state_sub_ = this->create_subscription<mavros_msgs::msg::ExtendedState>(
        "/mavros/extended_state", 10, std::bind(&FlightBase::extendedStateCB, this, std::placeholders::_1));

    // 解锁/上锁服务
    this->arming_client_ = this->create_client<mavros_msgs::srv::CommandBool>("/mavros/cmd/arming");

    // 飞行模式切换服务
    this->set_mode_client_ = this->create_client<mavros_msgs::srv::SetMode>("/mavros/set_mode");
    
    // VTOL切换服务
    this->vtol_transition_client_ = this->create_client<mavros_msgs::srv::CommandVtolTransition>("/mavros/cmd/vtol_transition");
}

void FlightBase::perceptionCB(const perception_pub::msg::PerceptionPub::SharedPtr msg) {
    this->perception_ = *msg;
}

void FlightBase::localPositionCB(const geometry_msgs::msg::PoseStamped::SharedPtr msg) {
    this->local_position_ = *msg;
}

void FlightBase::stateCB(const mavros_msgs::msg::State::SharedPtr msg) {
    this->state_ = *msg;

}

void FlightBase::extendedStateCB(const mavros_msgs::msg::ExtendedState::SharedPtr msg) {
    this->transition_state_ = *msg;
}

void FlightBase::setArmed(bool is_armed) {
    auto request = std::make_shared<mavros_msgs::srv::CommandBool::Request>();
    request->value = is_armed;
    this->arming_client_->async_send_request(
        request,
        [this, is_armed](rclcpp::Client<mavros_msgs::srv::CommandBool>::SharedFuture future) {
            const auto response = future.get();
            if (response->success) {
                this->is_armed_ = is_armed;
            }
        });
}

void FlightBase::setUnArmed(bool is_armed) {
    auto request = std::make_shared<mavros_msgs::srv::CommandBool::Request>();
    request->value = is_armed;
    this->arming_client_->async_send_request(
        request,
        [this, is_armed](rclcpp::Client<mavros_msgs::srv::CommandBool>::SharedFuture future) {
            const auto response = future.get();
            if (response->success) {
                this->is_armed_ = is_armed;
            }
        });
}

void FlightBase::setOffboardMode(bool is_offboard_mode) {
    auto request = std::make_shared<mavros_msgs::srv::SetMode::Request>();
    request->base_mode = 0;
    request->custom_mode = is_offboard_mode ? "OFFBOARD" : "POSCTL";
    this->set_mode_client_->async_send_request(
        request,
        [this, is_offboard_mode](rclcpp::Client<mavros_msgs::srv::SetMode>::SharedFuture future) {
            const auto response = future.get();
            if (response->mode_sent) {
                this->is_offboard_mode_ = is_offboard_mode;
            }
        });
}

void FlightBase::transitionToFixedWing(bool is_fixed_wing_mode) {
    auto request = std::make_shared<mavros_msgs::srv::CommandVtolTransition::Request>();
    request->header.stamp = this->now();
    request->state = is_fixed_wing_mode
        ? mavros_msgs::srv::CommandVtolTransition::Request::STATE_FW
        : mavros_msgs::srv::CommandVtolTransition::Request::STATE_MC;
    this->vtol_transition_client_->async_send_request(
        request,
        [this, is_fixed_wing_mode](rclcpp::Client<mavros_msgs::srv::CommandVtolTransition>::SharedFuture future) {
            const auto response = future.get();
            if (response->success) {
                this->is_fixed_wing_mode_ = is_fixed_wing_mode;
            }
        });
}

void FlightBase::publishWaypoint(double x, double y, double z, double qx, double qy, double qz, double qw) {
    this->waypoint_.header.frame_id = "map";
    this->waypoint_.header.stamp = this->now();
    this->waypoint_.pose.position.x = x;
    this->waypoint_.pose.position.y = y;
    this->waypoint_.pose.position.z = z;
    this->waypoint_.pose.orientation.x = qx;
    this->waypoint_.pose.orientation.y = qy;
    this->waypoint_.pose.orientation.z = qz;
    this->waypoint_.pose.orientation.w = qw;

    this->waypoint_pub_->publish(this->waypoint_);
}