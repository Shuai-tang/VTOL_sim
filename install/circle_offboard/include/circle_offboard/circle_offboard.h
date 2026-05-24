#ifndef CIRCLE_OFFBOARD_H
#define CIRCLE_OFFBOARD_H

#include <rclcpp/rclcpp.hpp>

#include <chrono>

#include "filghtBase.h"

class CircleOffboard : public FlightBase {
public:
    CircleOffboard();

private:
    void timerCB();

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Time start_time_;

    double center_x_{0.0};
    double center_y_{0.0};
    double altitude_{10.0};
    double radius_{5.0};
    double angular_speed_{0.2};
    double publish_rate_hz_{20.0};
    int warmup_count_{100};
    int publish_count_{0};
    bool offboard_started_{false};
};

#endif
