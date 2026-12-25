# reg4_client_cpp_pkg

## Description

Regression test for hierarchical interface names.


## Package Summary

- Package: `reg4_client_cpp_pkg`
- Node executable: `reg4_client_cpp_node`
- Node class: `Reg4ClientCppNode`
- Language: `C++`
- License: `Apache-2.0`

This node uses custom interfaces from the companion `reg4_client_cpp_pkg_interfaces` package. Build both packages from the same workspace.

## Generated Files

Project root:
- `README.md`
- `LICENSE`

Node package (`reg4_client_cpp_pkg/`):
- `package.xml`
- `launch/reg4_client_cpp_node.launch.py`
- `config/params.yaml`
- `CMakeLists.txt`
- `include/reg4_client_cpp_pkg/reg4_client_cpp_node.hpp`
- `src/reg4_client_cpp_node.cpp`
- `src/main.cpp`

Interface package (`reg4_client_cpp_pkg_interfaces/`):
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

The companion `reg4_client_cpp_pkg_interfaces` package is generated as a sibling package.
If it is empty, it is a lightweight extension point. When adding `.msg`, `.srv`,
or `.action` files later, enable the rosidl settings in that package and make
sure the node package depends on `reg4_client_cpp_pkg_interfaces`.

## Dependency Rules

Interface type dependencies are inferred from Topic, Service, and Action type
names. For example, `sensor_msgs/msg/Image` adds `sensor_msgs` and generates the
corresponding message include or import in the node code.

Inferred interface dependencies:
- `std_msgs`
- `std_srvs`
- `example_interfaces`

Extra dependencies are user-declared packages that the generated package should
depend on for later manual implementation work. They are added to package
metadata, CMake `find_package()`, and `ament_target_dependencies()`,
but the generator does not add arbitrary library includes or API calls for them.

Extra dependencies:
- None

## Run

```bash
ros2 launch reg4_client_cpp_pkg reg4_client_cpp_node.launch.py
```

## Lifecycle Operation

This package generates a ROS 2 Lifecycle node. After launch, configure and activate it:

```bash
ros2 lifecycle get /reg4_client_cpp_node
ros2 lifecycle set /reg4_client_cpp_node configure
ros2 lifecycle set /reg4_client_cpp_node activate
```

To stop active publishers and timers:

```bash
ros2 lifecycle set /reg4_client_cpp_node deactivate
```

## Topics

| Direction | Name | Type | QoS | Callback / Variable | Summary |
| --- | --- | --- | --- | --- | --- |
| Subscribe | robot/status | std_msgs/msg/String | Reliable, KeepLast, depth=10 | Callback: subscribe_callback |  |
Useful commands:

```bash
ros2 topic list
ros2 topic info robot/status
# ros2 topic pub robot/status std_msgs/msg/String '<yaml-message>'
```

## Services

| Role | Name | Type | Callback / Variable | Summary |
| --- | --- | --- | --- | --- |
| Client | robot/reset | std_srvs/srv/Trigger | reset_client |  |
Useful commands:

```bash
ros2 service list
ros2 service type robot/reset
```

## Actions

| Role | Name | Type | Callback Base | Summary |
| --- | --- | --- | --- | --- |
| Client | robot/fibonacci | example_interfaces/action/Fibonacci | fibonacci_action |  |
Useful commands:

```bash
ros2 action list
ros2 action info robot/fibonacci
```
## Action Client Note

Action Client helper functions such as `send_<action_name>_goal()` are not
called automatically. Call them from a timer, topic callback, service callback,
or other user-defined logic when the node should send a goal.


## Parameters

None.

This package does not define user parameters.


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
ros2 launch reg4_client_cpp_pkg reg4_client_cpp_node.launch.py
ros2 lifecycle set /reg4_client_cpp_node configure
ros2 lifecycle set /reg4_client_cpp_node activate
```
## Interface Package

The companion `reg4_client_cpp_pkg_interfaces` package is reserved for custom `.msg`, `.srv`, and `.action` definitions.

Place interface definition files under `msg/`, `srv/`, or `action/`.

If this package is empty, treat it as a lightweight extension point for future custom interfaces.

When adding custom interfaces later, enable the rosidl settings in
`CMakeLists.txt` and `package.xml`, then add a dependency from the node
package to the interface package.

The shared license text for the node and interface packages is stored in the project-root `LICENSE`.
The license declarations in both `package.xml` files remain authoritative package metadata.

