#include "../include/circle_offboard/circle_offboard.h"

#include <algorithm>
#include <cmath>
#include <memory>

CircleOffboard::CircleOffboard()
: FlightBase()
{
    center_x_ = this->declare_parameter<double>("center_x", 0.0);
    center_y_ = this->declare_parameter<double>("center_y", 0.0);
    altitude_ = this->declare_parameter<double>("altitude", 10.0);
    radius_ = this->declare_parameter<double>("radius", 5.0);
    angular_speed_ = this->declare_parameter<double>("angular_speed", 0.2);
    publish_rate_hz_ = this->declare_parameter<double>("publish_rate_hz", 20.0);
    warmup_count_ = this->declare_parameter<int>("warmup_count", 100);

    start_time_ = this->now();
    const auto period = std::chrono::duration<double>(1.0 / std::max(1.0, publish_rate_hz_));
    timer_ = this->create_wall_timer(
        std::chrono::duration_cast<std::chrono::nanoseconds>(period),
        std::bind(&CircleOffboard::timerCB, this));
}

void CircleOffboard::timerCB() {
    const double t = (this->now() - start_time_).seconds();
    const double angle = angular_speed_ * t;
    const double x = center_x_ + radius_ * std::cos(angle);
    const double y = center_y_ + radius_ * std::sin(angle);

    this->publishWaypoint(x, y, altitude_, 0.0, 0.0, 0.0, 1.0);
    ++publish_count_;

    if (!offboard_started_ && publish_count_ >= warmup_count_) {
        this->setOffboardMode(true);
        this->setArmed(true);
        offboard_started_ = true;
    }
}

int main(int argc, char ** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<CircleOffboard>());
    rclcpp::shutdown();
    return 0;
}
