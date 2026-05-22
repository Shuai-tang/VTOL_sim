# Drones

Local Gazebo Sim drone models for this project.

## px4_quadtailsitter_front_cam

PX4 quad tailsitter VTOL model with a fixed forward-facing monocular camera.

Source model:

- `/home/tangsh/PX4-Autopilot/Tools/simulation/gz/models/quadtailsitter`
- `/home/tangsh/PX4-Autopilot/Tools/simulation/gz/models/airspeed`
- Camera settings are based on PX4's `mono_cam` Gazebo Sim model.

Camera:

- Link: `front_camera_link`
- Sensor: `front_camera`
- Resolution: `1280x720`
- Update rate: `30 Hz`
- Optical axis: forward along the tailsitter aircraft `+Z` direction

Use it from a world file with:

```xml
<include>
  <uri>model://px4_quadtailsitter_front_cam</uri>
  <pose>0 0 0.15 0 0 0</pose>
</include>
```

Before launching a world that uses `model://px4_quadtailsitter_front_cam`, add this directory to the Gazebo resource path:

```bash
export GZ_SIM_RESOURCE_PATH=$GZ_SIM_RESOURCE_PATH:/home/tangsh/vtol_gudiance/sim_world/drones
```
