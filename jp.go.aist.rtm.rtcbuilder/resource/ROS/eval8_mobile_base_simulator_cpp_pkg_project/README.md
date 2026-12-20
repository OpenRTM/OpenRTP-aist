# eval8_mobile_base_simulator_cpp_pkg

## Description
Lifecycle differential-drive mobile base simulator that integrates velocity commands and publishes odometry and path data.

## Package Summary

- Package: `eval8_mobile_base_simulator_cpp_pkg`
- Node executable: `mobile_base_simulator_node`
- Node class: `MobileBaseSimulatorNode`
- Language: `C++`
- License: `BSD-3-Clause`


## Generated Files

Project root:
- `README.md`
- `LICENSE`

Node package (`eval8_mobile_base_simulator_cpp_pkg/`):
- `package.xml`
- `launch/mobile_base_simulator_node.launch.py`
- `config/params.yaml`
- `CMakeLists.txt`
- `include/eval8_mobile_base_simulator_cpp_pkg/mobile_base_simulator_node.hpp`
- `src/mobile_base_simulator_node.cpp`
- `src/main.cpp`

Interface package (`eval8_mobile_base_simulator_cpp_pkg_interfaces/`):
- `package.xml`
- `CMakeLists.txt`
- `msg/`
- `srv/`
- `action/`

## Build

From the generated workspace directory:

```bash
colcon build
source install/setup.bash
```

## Distribution Notes

`.deb` is the Ubuntu / Debian install package format. For official ROS 2 style
distribution, prefer `bloom`; it reads `package.xml` and generates the release
metadata used by the ROS packaging workflow.

This generated package keeps build-time and runtime dependencies explicit in
`package.xml` so the package is easier to review before a bloom release.

For C++ packages, CPack can be used as a simple local `.deb` helper when an optional CPack DEB block is enabled in `CMakeLists.txt`. Keep this separate from the normal `colcon build` flow, and prefer bloom for ROS 2 release workflows.

The companion `eval8_mobile_base_simulator_cpp_pkg_interfaces` package is generated as a sibling package.
If it is empty, it is a lightweight extension point. When adding `.msg`, `.srv`,
or `.action` files later, enable the rosidl settings in that package and make
sure the node package depends on `eval8_mobile_base_simulator_cpp_pkg_interfaces`.

## Dependency Rules

Interface type dependencies are inferred from Topic, Service, and Action type
names. For example, `sensor_msgs/msg/Image` adds `sensor_msgs` and generates the
corresponding message include or import in the node code.

Inferred interface dependencies:
- `nav_msgs`
- `geometry_msgs`
- `std_srvs`

Extra dependencies are user-declared packages that the generated package should
depend on for later manual implementation work. They are added to package
metadata, CMake `find_package()`, and `ament_target_dependencies()`,
but the generator does not add arbitrary library includes or API calls for them.

Extra dependencies:
- None

## Run

```bash
ros2 launch eval8_mobile_base_simulator_cpp_pkg mobile_base_simulator_node.launch.py
```

## Lifecycle Operation

This package generates a ROS 2 Lifecycle node. After launch, configure and activate it:

```bash
ros2 lifecycle get /mobile_base_simulator_node
ros2 lifecycle set /mobile_base_simulator_node configure
ros2 lifecycle set /mobile_base_simulator_node activate
```

To stop active publishers and timers:

```bash
ros2 lifecycle set /mobile_base_simulator_node deactivate
```

## Topics

| Direction | Name | Type | QoS | Callback / Variable | Summary |
| --- | --- | --- | --- | --- | --- |
| Publish | odom | nav_msgs/msg/Odometry | Best_Effort, KeepLast, depth=10 | Publisher variable: odom_publisher | Publish the simulated robot pose and velocity. |
| Publish | robot_path | nav_msgs/msg/Path | Reliable, KeepLast, depth=5 | Publisher variable: robot_path_publisher | Publish the simulated robot trajectory as a bounded path. |
| Subscribe | cmd_vel | geometry_msgs/msg/Twist | Reliable, KeepLast, depth=10 | Callback: cmd_vel_callback | Receive linear and angular velocity commands. |

Useful commands:

```bash
ros2 topic list
ros2 topic info odom
ros2 topic echo odom
ros2 topic info robot_path
ros2 topic echo robot_path
ros2 topic info cmd_vel
# ros2 topic pub cmd_vel geometry_msgs/msg/Twist '<yaml-message>'
```

## Services

| Role | Name | Type | Callback / Variable | Summary |
| --- | --- | --- | --- | --- |
| Server | reset_pose | std_srvs/srv/Trigger | handle_reset_pose | Reset the simulated robot pose and trajectory. |

Useful commands:

```bash
ros2 service list
ros2 service type reset_pose
# ros2 service call reset_pose std_srvs/srv/Trigger '<yaml-request>'
```

## Actions

None.

## Parameters

| Name | Type | Default | Min | Max | Step | ReadOnly | Summary |
| --- | --- | --- | --- | --- | --- | --- | --- |
| initial_x | double | 0.0 | -100.0 | 100.0 | 0.1 | true | - |
| initial_y | double | 0.0 | -100.0 | 100.0 | 0.1 | true | - |
| initial_yaw | double | 0.0 | -3.14159 | 3.14159 | 0.01 | true | - |
| cmd_vel_timeout_sec | double | 0.5 | 0.05 | 10.0 | 0.05 | false | - |
| max_path_points | int | 1000 | 1.0 | 10000.0 | 1.0 | false | - |
| odom_frame_id | string | odom | - | - | - | true | - |
| base_frame_id | string | base_link | - | - | - | true | - |

Parameter values are generated in `config/params.yaml`.

`ReadOnly=true` is generated as ROS 2 `ParameterDescriptor.read_only`. This marks
the parameter as read-only after declaration. `min`, `max`, and `step` are
preserved as ROS Profile / documentation information only. They are not used for
automatic runtime checks in the generated node. If the node must reject
out-of-range values, implement the required validation manually in
`on_set_parameters()`.

Useful commands:

```bash
ros2 param list /mobile_base_simulator_node
ros2 param dump /mobile_base_simulator_node
# ros2 param set /mobile_base_simulator_node <parameter_name> <value>
```

## Timers

| Name | Period | Callback | Description |
| --- | --- | --- | --- |
| simulation_timer | 0.02 sec | simulation_timer_callback | Integrate the latest velocity command and publish simulated odometry. |
| path_publish_timer | 0.2 sec | path_publish_timer_callback | Publish the accumulated simulated robot path. |

Timers are created during `on_configure`, started during `on_activate`, and stopped during `on_deactivate`.

## Manual Editing Guide

- Add topic receive logic in generated subscriber callbacks.
- Add publish logic after the lifecycle node is active. Lifecycle publishers should publish after activation.
- Add service server behavior in generated service callback functions.
- Fill service client request fields before calling the generated client helper.
- Fill action goal, feedback, and result fields according to the selected action type.
- Add timer behavior in generated timer callbacks.
- Keep reusable helper functions near the generated callback that uses them, or add a clearly named user helper section.

## Quick Evaluation Checklist

```bash
colcon build
source install/setup.bash
ros2 launch eval8_mobile_base_simulator_cpp_pkg mobile_base_simulator_node.launch.py
ros2 lifecycle set /mobile_base_simulator_node configure
ros2 lifecycle set /mobile_base_simulator_node activate
```

## Interface Package

The companion `eval8_mobile_base_simulator_cpp_pkg_interfaces` package is reserved for custom `.msg`, `.srv`, and `.action` definitions.

Place interface definition files under `msg/`, `srv/`, or `action/`.

If this package is empty, treat it as a lightweight extension point for future custom interfaces.

When adding custom interfaces later, enable the rosidl settings in
`CMakeLists.txt` and `package.xml`, then add a dependency from the node
package to the interface package.

The shared license text for the node and interface packages is stored in the project-root `LICENSE`.
The license declarations in both `package.xml` files remain authoritative package metadata.