# Camera-to-target line-of-sight timestamp.
std_msgs/Header header

# Camera-to-target true distance in meters.
float64 distance

# Line-of-sight angle in radians.
float64 angle_normal
float64 angle_tangential

# Line-of-sight angular velocity in radians per second.
float64 angular_velocity_normal         # normal
float64 angular_velocity_tangential     # tangential
