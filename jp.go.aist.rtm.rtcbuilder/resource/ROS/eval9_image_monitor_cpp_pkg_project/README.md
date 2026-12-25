# eval9_image_monitor_cpp_pkg

## Description

Detect faces in camera images and publish face presence.


## Package Summary

- Package: `eval9_image_monitor_cpp_pkg`
- Node executable: `eval9_image_monitor_node`
- Node class: `Eval9ImageMonitorNode`
- Language: `C++`
- License: `Apache-2.0`


## Generated Files

Project root:
- `README.md`
- `LICENSE`

Node package (`eval9_image_monitor_cpp_pkg/`):
- `package.xml`
- `launch/eval9_image_monitor_node.launch.py`
- `config/params.yaml`
- `CMakeLists.txt`
- `include/eval9_image_monitor_cpp_pkg/eval9_image_monitor_node.hpp`
- `src/eval9_image_monitor_node.cpp`
- `src/main.cpp`

Interface package (`eval9_image_monitor_cpp_pkg_interfaces/`):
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
The companion `eval9_image_monitor_cpp_pkg_interfaces` package is generated as a sibling package.
If it is empty, it is a lightweight extension point. When adding `.msg`, `.srv`,
or `.action` files later, enable the rosidl settings in that package and make
sure the node package depends on `eval9_image_monitor_cpp_pkg_interfaces`.

## Dependency Rules

Interface type dependencies are inferred from Topic, Service, and Action type
names. For example, `sensor_msgs/msg/Image` adds `sensor_msgs` and generates the
corresponding message include or import in the node code.

Inferred interface dependencies:
- `std_msgs`
- `sensor_msgs`

Extra dependencies are user-declared packages that the generated package should
depend on for later manual implementation work. They are added to package
metadata, CMake `find_package()`, and `ament_target_dependencies()`,
but the generator does not add arbitrary library includes or API calls for them.

Extra dependencies:
- `cv_bridge`

## Run

```bash
ros2 launch eval9_image_monitor_cpp_pkg eval9_image_monitor_node.launch.py
```

## Lifecycle Operation

This package generates a ROS 2 Lifecycle node. After launch, configure and activate it:

```bash
ros2 lifecycle get /eval9_image_monitor_node
ros2 lifecycle set /eval9_image_monitor_node configure
ros2 lifecycle set /eval9_image_monitor_node activate
```

To stop active publishers and timers:

```bash
ros2 lifecycle set /eval9_image_monitor_node deactivate
```

## Topics

| Direction | Name | Type | QoS | Callback / Variable | Summary |
| --- | --- | --- | --- | --- | --- |
| Publish | face_detected | std_msgs/msg/Bool | Reliable, KeepLast, depth=10 | Publisher variable: face_detected_publisher | Whether a face is detected in the received image. |
| Subscribe | camera/image_raw | sensor_msgs/msg/Image | Reliable, KeepLast, depth=10 | Callback: image_raw_callback | Camera RGB image |
Useful commands:

```bash
ros2 topic list
ros2 topic info face_detected
ros2 topic echo face_detected
ros2 topic info camera/image_raw
# ros2 topic pub camera/image_raw sensor_msgs/msg/Image '<yaml-message>'
```

## Services

None.

## Actions

None.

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
ros2 launch eval9_image_monitor_cpp_pkg eval9_image_monitor_node.launch.py
ros2 lifecycle set /eval9_image_monitor_node configure
ros2 lifecycle set /eval9_image_monitor_node activate
```

## Interface Package

The companion `eval9_image_monitor_cpp_pkg_interfaces` package is reserved for custom `.msg`, `.srv`, and `.action` definitions.

Place interface definition files under `msg/`, `srv/`, or `action/`.

If this package is empty, treat it as a lightweight extension point for future custom interfaces.

When adding custom interfaces later, enable the rosidl settings in
`CMakeLists.txt` and `package.xml`, then add a dependency from the node
package to the interface package.

The shared license text for the node and interface packages is stored in the project-root `LICENSE`.
The license declarations in both `package.xml` files remain authoritative package metadata.