#ifndef FLIGHTBASE_H
#define FLIGHTBASE_H

#include <rclcpp/rclcpp.hpp>

#include <string>

#include <geometry_msgs/msg/pose_stamped.hpp>
#include <geometry_msgs/msg/twist_stamped.hpp>
#include <mavros_msgs/msg/attitude_target.hpp>
#include <mavros_msgs/msg/extended_state.hpp>
#include <mavros_msgs/msg/global_position_target.hpp>
#include <mavros_msgs/msg/position_target.hpp>
#include <mavros_msgs/msg/state.hpp>
#include <mavros_msgs/msg/thrust.hpp>
#include <mavros_msgs/srv/command_bool.hpp>
#include <mavros_msgs/srv/command_vtol_transition.hpp>
#include <mavros_msgs/srv/set_mode.hpp>
#include <perception_pub/msg/perception_pub.hpp>
#include <sensor_msgs/msg/battery_state.hpp>
#include <sensor_msgs/msg/nav_sat_fix.hpp>

class FlightBase : public rclcpp::Node {
public:
    FlightBase();
    void initParam();                                                                   // 初始化参数
    void registerPub();                                                                 // 注册发布者
    void registerCallback();                                                            // 注册回调函数
    
    void perceptionCB(const perception_pub::msg::PerceptionPub::SharedPtr msg);         // 感知回调函数
    void localPositionCB(const geometry_msgs::msg::PoseStamped::SharedPtr msg);         // 本地位置回调函数
    void stateCB(const mavros_msgs::msg::State::SharedPtr msg);                         // 状态回调函数
    void extendedStateCB(const mavros_msgs::msg::ExtendedState::SharedPtr msg);         // VTOL 状态回调函数

    void setArmed(bool is_armed);                                                                       // 上锁
    void setUnArmed(bool is_armed);                                                                     // 解锁
    void setOffboardMode(bool is_offboard_mode);                                                        // 切换offborad模式
    void transitionToFixedWing(bool is_fixed_wing_mode);                                                // 垂起形态转换
    void publishWaypoint(double x, double y, double z, double qx, double qy, double qz, double qw);     // 航路点发布
    
protected:
    rclcpp::Subscription<perception_pub::msg::PerceptionPub>::SharedPtr perception_sub_;        // 感知
    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr local_position_sub_;       // 本地位置
    rclcpp::Subscription<mavros_msgs::msg::State>::SharedPtr state_sub_;                        // 状态
    rclcpp::Subscription<mavros_msgs::msg::ExtendedState>::SharedPtr transiton_state_sub_;       // VTOL 状态
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr waypoint_pub_;                 // 发布航路点
    rclcpp::Client<mavros_msgs::srv::CommandBool>::SharedPtr arming_client_;                    // 解锁/上锁
    rclcpp::Client<mavros_msgs::srv::SetMode>::SharedPtr set_mode_client_;                      // 飞行模式切换
    rclcpp::Client<mavros_msgs::srv::CommandVtolTransition>::SharedPtr vtol_transition_client_; // VTOL切换

    perception_pub::msg::PerceptionPub perception_;           // 感知
    geometry_msgs::msg::PoseStamped local_position_;          // 纯位置控制
    mavros_msgs::msg::PositionTarget position_target_;        // 混合控制
    mavros_msgs::msg::State state_;                           // 状态
    mavros_msgs::msg::ExtendedState transition_state_;        // VTOL状态
    geometry_msgs::msg::PoseStamped waypoint_;                // 航路点

    bool is_armed_;                                            // 是否解锁
    bool is_offboard_mode_;                                    // 是否offboard模式
    bool is_fixed_wing_mode_;                                  // 是否固定翼模式

};

#endif