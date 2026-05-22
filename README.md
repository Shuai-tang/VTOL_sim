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

### 目前共提供两个仿真世界
- **动态靶***
```
ros2 launch /home/tangsh/vtol_gudiance/sim_world/launch/world_dynamic_gudiance.launch
```
- **静态靶**
```
ros2 launch /home/tangsh/vtol_gudiance/sim_world/launch/world_static_gudiance.launch
```

- **TODO**: 后续会加上多机仿真，包括打四旋翼/垂起/车辆等其他仿真环境