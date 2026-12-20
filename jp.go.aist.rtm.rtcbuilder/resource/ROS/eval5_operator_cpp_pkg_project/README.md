# eval5_operator_cpp_pkg

## Description
C++ operator-side all-in-one sample node that uses the robot interface package.

## Package Summary

- Package: `eval5_operator_cpp_pkg`
- Node executable: `eval5_operator_node`
- Node class: `Eval5OperatorNode`
- Language: `C++`
- License: `LGPL-3.0`


## Generated Files

Project root:
- `README.md`
- `LICENSE`

Node package (`eval5_operator_cpp_pkg/`):
- `package.xml`
- `launch/eval5_operator_node.launch.py`
- `config/params.yaml`
- `CMakeLists.txt`
- `include/eval5_operator_cpp_pkg/eval5_operator_node.hpp`
- `src/eval5_operator_node.cpp`
- `src/main.cpp`

Interface package (`eval5_operator_cpp_pkg_interfaces/`):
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

The companion `eval5_operator_cpp_pkg_interfaces` package is generated as a sibling package.
If it is empty, it is a lightweight extension point. When adding `.msg`, `.srv`,
or `.action` files later, enable the rosidl settings in that package and make
sure the node package depends on `eval5_operator_cpp_pkg_interfaces`.

## Dependency Rules

Interface type dependencies are inferred from Topic, Service, and Action type
names. For example, `sensor_msgs/msg/Image` adds `sensor_msgs` and generates the
corresponding message include or import in the node code.

Inferred interface dependencies:
- `geometry_msgs`
- `eval5_robot_cpp_pkg_interfaces`

Extra dependencies are user-declared packages that the generated package should
depend on for later manual implementation work. They are added to package
metadata, CMake `find_package()`, and `ament_target_dependencies()`,
but the generator does not add arbitrary library includes or API calls for them.

Extra dependencies:
- None

## Run

```bash
ros2 launch eval5_operator_cpp_pkg eval5_operator_node.launch.py
```

## Lifecycle Operation

This package generates a ROS 2 Lifecycle node. After launch, configure and activate it:

```bash
ros2 lifecycle get /eval5_operator_node
ros2 lifecycle set /eval5_operator_node configure
ros2 lifecycle set /eval5_operator_node activate
```

To stop active publishers and timers:

```bash
ros2 lifecycle set /eval5_operator_node deactivate
```

## Topics

| Direction | Name | Type | QoS | Callback / Variable | Summary |
| --- | --- | --- | --- | --- | --- |
| Publish | cmd_vel | geometry_msgs/msg/Twist | Reliable, Keep Last, depth=10 | Publisher variable: cmd_vel_publisher | Publish velocity command. |
| Subscribe | robot_status | eval5_robot_cpp_pkg_interfaces/msg/CustomStatus | Reliable, Keep Last, depth=10 | Callback: robot_status_callback | Receive custom robot status. |

Useful commands:

```bash
ros2 topic list
ros2 topic info cmd_vel
ros2 topic echo cmd_vel
ros2 topic info robot_status
# ros2 topic pub robot_status eval5_robot_cpp_pkg_interfaces/msg/CustomStatus '<yaml-message>'
```

## Services

| Role | Name | Type | Callback / Variable | Summary |
| --- | --- | --- | --- | --- |
| Client | set_mode | eval5_robot_cpp_pkg_interfaces/srv/SetMode | set_mode_client | Request robot operation mode. |

Useful commands:

```bash
ros2 service list
ros2 service type set_mode
```

## Actions

| Role | Name | Type | Callback Base | Summary |
| --- | --- | --- | --- | --- |
| Client | move_to_target | eval5_robot_cpp_pkg_interfaces/action/MoveToTarget | move_to_target_action | Send move target goal. |

Useful commands:

```bash
ros2 action list
ros2 action info move_to_target
```

## Action Client Note

Action Client helper functions such as `send_<action_name>_goal()` are not
called automatically. Call them from a timer, topic callback, service callback,
or other user-defined logic when the node should send a goal.

## Parameters

| Name | Type | Default | Min | Max | Step | ReadOnly | Summary |
| --- | --- | --- | --- | --- | --- | --- | --- |
| operator_name | string | operator | - | - | - | true | Operator name. |

Parameter values are generated in `config/params.yaml`.

`ReadOnly=true` is generated as ROS 2 `ParameterDescriptor.read_only`. This marks
the parameter as read-only after declaration. `min`, `max`, and `step` are
preserved as ROS Profile / documentation information only. They are not used for
automatic runtime checks in the generated node. If the node must reject
out-of-range values, implement the required validation manually in
`on_set_parameters()`.

Useful commands:

```bash
ros2 param list /eval5_operator_node
ros2 param dump /eval5_operator_node
# ros2 param set /eval5_operator_node <parameter_name> <value>
```

## Timers

| Name | Period | Callback | Description |
| --- | --- | --- | --- |
| command_timer | 1.0 sec | command_timer_callback | Publish commands periodically. |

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
ros2 launch eval5_operator_cpp_pkg eval5_operator_node.launch.py
ros2 lifecycle set /eval5_operator_node configure
ros2 lifecycle set /eval5_operator_node activate
```

## Interface Package

The companion `eval5_operator_cpp_pkg_interfaces` package is reserved for custom `.msg`, `.srv`, and `.action` definitions.

Place interface definition files under `msg/`, `srv/`, or `action/`.

If this package is empty, treat it as a lightweight extension point for future custom interfaces.

When adding custom interfaces later, enable the rosidl settings in
`CMakeLists.txt` and `package.xml`, then add a dependency from the node
package to the interface package.

The shared license text for the node and interface packages is stored in the project-root `LICENSE`.
The license declarations in both `package.xml` files remain authoritative package metadata.