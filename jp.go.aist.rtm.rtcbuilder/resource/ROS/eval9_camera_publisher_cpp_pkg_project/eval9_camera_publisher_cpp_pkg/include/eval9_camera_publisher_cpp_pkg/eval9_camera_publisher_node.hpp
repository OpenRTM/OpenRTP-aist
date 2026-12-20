#ifndef EVAL9_CAMERA_PUBLISHER_CPP_PKG__EVAL9_CAMERA_PUBLISHER_NODE_HPP_
#define EVAL9_CAMERA_PUBLISHER_CPP_PKG__EVAL9_CAMERA_PUBLISHER_NODE_HPP_

#include "sensor_msgs/msg/image.hpp"
#include "rcl_interfaces/msg/floating_point_range.hpp"
#include "rcl_interfaces/msg/integer_range.hpp"
#include "rcl_interfaces/msg/parameter_descriptor.hpp"
#include "rcl_interfaces/msg/set_parameters_result.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "rclcpp_lifecycle/lifecycle_publisher.hpp"
#include <future>
#include <memory>
#include <string>
#include <vector>

namespace eval9_camera_publisher_cpp_pkg
{

class Eval9CameraPublisherNode : public rclcpp_lifecycle::LifecycleNode
{
public:

  explicit Eval9CameraPublisherNode(const rclcpp::NodeOptions & options = rclcpp::NodeOptions());
  ~Eval9CameraPublisherNode() override = default;

  // ============================================================
  // Lifecycle callbacks
  // ============================================================

  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_configure(const rclcpp_lifecycle::State & state) override;

  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_activate(const rclcpp_lifecycle::State & state) override;

  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_deactivate(const rclcpp_lifecycle::State & state) override;

  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_cleanup(const rclcpp_lifecycle::State & state) override;

  // Optional: on_shutdown. Uncomment this declaration and the matching definition to use it.
  //   rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  //   on_shutdown(const rclcpp_lifecycle::State & state) override;

  // Optional: on_error. Uncomment this declaration and the matching definition to use it.
  //   rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  //   on_error(const rclcpp_lifecycle::State & state) override;

private:
  // ============================================================
  // Parameter handling
  // ============================================================

  void declare_parameters();
  rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr param_cb_handle_;
  rcl_interfaces::msg::SetParametersResult on_set_parameters(const std::vector<rclcpp::Parameter> & params);

  // ============================================================
  // Topic handles and callbacks
  // ============================================================

  rclcpp_lifecycle::LifecyclePublisher<sensor_msgs::msg::Image>::SharedPtr image_raw_publisher_;

  // ============================================================
  // Timer handles and callbacks
  // ============================================================

  /*!
   * Capture frame
   */
  rclcpp::TimerBase::SharedPtr capture_timer_;
  void capture_timer_callback();

};

}  // namespace eval9_camera_publisher_cpp_pkg

#endif  // EVAL9_CAMERA_PUBLISHER_CPP_PKG__EVAL9_CAMERA_PUBLISHER_NODE_HPP_
