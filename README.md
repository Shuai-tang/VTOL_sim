<h2 align="center">VTOL-Gudiance</h2>
<p align="center">
  <img src="https://img.shields.io/badge/PX4--Autopilot-005CAF?style=flat-square" alt="PX4" />
  <img src="https://img.shields.io/badge/ROS-Humble-22314E?style=flat-square" alt="ROS Humble" />
  <img src="https://img.shields.io/badge/Ubuntu-22.04-E95420?style=flat-square" alt="Ubuntu 22.04" />
  <img src="https://img.shields.io/badge/MAVROS-2D6CDF?style=flat-square" alt="MAVROS" />
  <img src="https://img.shields.io/badge/Gazebo%20Sim-8-F58113?style=flat-square" alt="Gazebo Sim 8" />
  <img src="https://img.shields.io/badge/Python-3.10-3776AB?style=flat-square" alt="Python 3.10" />
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square" alt="C++17" />
</p>

### 仿真世界
- **动态靶**
```
ros2 launch /home/tangsh/vtol_gudiance/sim_world/launch/world_dynamic_gudiance.launch
```
- **静态靶**
```
ros2 launch /home/tangsh/vtol_gudiance/sim_world/launch/world_static_gudiance.launch
```

- **TODO**: 后续会加上多机仿真，包括打四旋翼/垂起/车辆等其他仿真环境

### MAVROS话题及msg
#### 位置控制
- 位置航路点发布
  - 消息```geometry_msgs/PoseStamped.msg```
  - 话题名称```/mavros/setpoint_position/local```

- 接口信息

**PoseStamped.msg**
```
std_msgs/Header header
Pose pose
```
**Pose.msg**
```
Point position
Quaternion orientation
```

#### 混合控制
- 混合控制发布
  - 消息```mavros_msgs/PositionTarget```
  - 话题名```/mavros/setpoint_raw/local```

- 接口信息
```
std_msgs/Header header                         # 消息头，包含时间戳 stamp 和坐标系 frame_id

uint8 coordinate_frame                         # 坐标系选择，决定 position/velocity 等数据按哪个坐标系解释
uint8 FRAME_LOCAL_NED = 1                      # 本地 NED 坐标系，原点固定，x北 y东 z下
uint8 FRAME_LOCAL_OFFSET_NED = 7               # 本地 NED 偏移坐标系，相对当前位置的偏移量
uint8 FRAME_BODY_NED = 8                       # 机体系 NED，x前 y右 z下，随飞机机头方向变化
uint8 FRAME_BODY_OFFSET_NED = 9                # 机体系 NED 偏移坐标系，相对飞机当前位置和机体方向的偏移量

uint16 type_mask                               # 控制掩码，指定哪些字段被忽略；多个 IGNORE 标志可按位或组合
uint16 IGNORE_PX = 1                           # 忽略 position.x
uint16 IGNORE_PY = 2                           # 忽略 position.y
uint16 IGNORE_PZ = 4                           # 忽略 position.z
uint16 IGNORE_VX = 8                           # 忽略 velocity.x
uint16 IGNORE_VY = 16                          # 忽略 velocity.y
uint16 IGNORE_VZ = 32                          # 忽略 velocity.z
uint16 IGNORE_AFX = 64                         # 忽略 acceleration_or_force.x
uint16 IGNORE_AFY = 128                        # 忽略 acceleration_or_force.y
uint16 IGNORE_AFZ = 256                        # 忽略 acceleration_or_force.z
uint16 FORCE = 512                             # 将 acceleration_or_force 按力来解释，否则按加速度解释
uint16 IGNORE_YAW = 1024                       # 忽略 yaw 航向角
uint16 IGNORE_YAW_RATE = 2048                  # 忽略 yaw_rate 航向角速度

geometry_msgs/Point position                   # 期望位置，单位 m
geometry_msgs/Vector3 velocity                 # 期望速度，单位 m/s
geometry_msgs/Vector3 acceleration_or_force    # 期望加速度 m/s^2，或在 FORCE 标志置位时表示力
float32 yaw                                    # 期望航向角，单位 rad
float32 yaw_rate                               # 期望航向角速度，单位 rad/s
```