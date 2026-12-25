# eval8_mission_manager_cpp_pkg

## Description
Lifecycle mission manager that sends target poses to the pose controller.

## Package Summary

- Package: `eval8_mission_manager_cpp_pkg`
- Node executable: `mission_manager_node`
- Node class: `MissionManagerNode`
- Language: `C++`
- License: `GPL-3.0`


## Generated Files

Project root:
- `README.md`
- `LICENSE`

Node package (`eval8_mission_manager_cpp_pkg/`):
- `package.xml`
- `launch/mission_manager_node.launch.py`
- `config/params.yaml`
- `CMakeLists.txt`
- `include/eval8_mission_manager_cpp_pkg/mission_manager_node.hpp`
- `src/mission_manager_node.cpp`
- `src/main.cpp`

Interface package (`eval8_mission_manager_cpp_pkg_interfaces/`):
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

The companion `eval8_mission_manager_cpp_pkg_interfaces` package is generated as a sibling package.
If it is empty, it is a lightweight extension point. When adding `.msg`, `.srv`,
or `.action` files later, enable the rosidl settings in that package and make
sure the node package depends on `eval8_mission_manager_cpp_pkg_interfaces`.

## Dependency Rules

Interface type dependencies are inferred from Topic, Service, and Action type
names. For example, `sensor_msgs/msg/Image` adds `sensor_msgs` and generates the
corresponding message include or import in the node code.

Inferred interface dependencies:
- `std_srvs`
- `eval8_pose_controller_cpp_pkg_interfaces`

Extra dependencies are user-declared packages that the generated package should
depend on for later manual implementation work. They are added to package
metadata, CMake `find_package()`, and `ament_target_dependencies()`,
but the generator does not add arbitrary library includes or API calls for them.

Extra dependencies:
- None

## Run

```bash
ros2 launch eval8_mission_manager_cpp_pkg mission_manager_node.launch.py
```

## Lifecycle Operation

This package generates a ROS 2 Lifecycle node. After launch, configure and activate it:

```bash
ros2 lifecycle get /mission_manager_node
ros2 lifecycle set /mission_manager_node configure
ros2 lifecycle set /mission_manager_node activate
```

To stop active publishers and timers:

```bash
ros2 lifecycle set /mission_manager_node deactivate
```

## Topics

None.

## Services

| Role | Name | Type | Callback / Variable | Summary |
| --- | --- | --- | --- | --- |
| Server | start_mission | std_srvs/srv/Trigger | handle_start_mission | Start the configured move-to-pose mission. |

Useful commands:

```bash
ros2 service list
ros2 service type start_mission
# ros2 service call start_mission std_srvs/srv/Trigger '<yaml-request>'
```

## Actions

| Role | Name | Type | Callback Base | Summary |
| --- | --- | --- | --- | --- |
| Client | move_to_pose | eval8_pose_controller_cpp_pkg_interfaces/action/MoveToPose | move_to_pose | Send a target pose goal to the pose controller. |

Useful commands:

```bash
ros2 action list
ros2 action info move_to_pose
```

## Action Client Note

Action Client helper functions such as `send_<action_name>_goal()` are not
called automatically. Call them from a timer, topic callback, service callback,
or other user-defined logic when the node should send a goal.

## Parameters

| Name | Type | Default | Min | Max | Step | ReadOnly | Summary |
| --- | --- | --- | --- | --- | --- | --- | --- |
| target_x | double | 2.0 | -100.0 | 100.0 | 0.1 | false | - |
| target_y | double | 1.0 | -100.0 | 100.0 | 0.1 | false | - |
| target_yaw | double | 0.0 | -3.14159 | 3.14159 | 0.01 | false | - |
| goal_timeout_sec | double | 30.0 | 0.1 | 300.0 | 0.1 | false | - |

Parameter values are generated in `config/params.yaml`.

`ReadOnly=true` is generated as ROS 2 `ParameterDescriptor.read_only`. This marks
the parameter as read-only after declaration. `min`, `max`, and `step` are
preserved as ROS Profile / documentation information only. They are not used for
automatic runtime checks in the generated node. If the node must reject
out-of-range values, implement the required validation manually in
`on_set_parameters()`.

Useful commands:

```bash
ros2 param list /mission_manager_node
ros2 param dump /mission_manager_node
# ros2 param set /mission_manager_node <parameter_name> <value>
```

## Timers

None.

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
ros2 launch eval8_mission_manager_cpp_pkg mission_manager_node.launch.py
ros2 lifecycle set /mission_manager_node configure
ros2 lifecycle set /mission_manager_node activate
```

## Interface Package

The companion `eval8_mission_manager_cpp_pkg_interfaces` package is reserved for custom `.msg`, `.srv`, and `.action` definitions.

Place interface definition files under `msg/`, `srv/`, or `action/`.

If this package is empty, treat it as a lightweight extension point for future custom interfaces.

When adding custom interfaces later, enable the rosidl settings in
`CMakeLists.txt` and `package.xml`, then add a dependency from the node
package to the interface package.

The shared license text for the node and interface packages is stored in the project-root `LICENSE`.
The license declarations in both `package.xml` files remain authoritative package metadata.