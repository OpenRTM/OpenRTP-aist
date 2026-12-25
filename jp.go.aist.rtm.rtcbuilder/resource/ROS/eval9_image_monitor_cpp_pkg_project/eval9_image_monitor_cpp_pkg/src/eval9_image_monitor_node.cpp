#include "eval9_image_monitor_cpp_pkg/eval9_image_monitor_node.hpp"

#include <chrono>
#include <functional>
#include <future>
#include <thread>

using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

namespace eval9_image_monitor_cpp_pkg
{

Eval9ImageMonitorNode::Eval9ImageMonitorNode(const rclcpp::NodeOptions & options)
: rclcpp_lifecycle::LifecycleNode("eval9_image_monitor_node", options)
{
  RCLCPP_INFO(this->get_logger(), "[Constructor] Node created.");
}

// ============================================================
// Lifecycle callbacks
// ============================================================

CallbackReturn Eval9ImageMonitorNode::on_configure(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_configure] called.");
  // TODO: Implement initialization required for this lifecycle transition.
  // Publish Topic: face_detected
  // Type: std_msgs/msg/Bool
  // Description: Whether a face is detected in the received image.
  face_detected_publisher_ = this->create_publisher<std_msgs::msg::Bool>("face_detected", rclcpp::QoS(10).reliable());
  image_raw_sub_ = this->create_subscription<sensor_msgs::msg::Image>("camera/image_raw", rclcpp::QoS(10).reliable(), std::bind(&Eval9ImageMonitorNode::image_raw_callback, this, std::placeholders::_1));
  return CallbackReturn::SUCCESS;
}

CallbackReturn Eval9ImageMonitorNode::on_activate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_activate] called.");
  // TODO: Start processing required while the node is active.
  if (face_detected_publisher_) { face_detected_publisher_->on_activate(); }
  return CallbackReturn::SUCCESS;
}

CallbackReturn Eval9ImageMonitorNode::on_deactivate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_deactivate] called.");
  // TODO: Stop processing before returning to the inactive state.
  if (face_detected_publisher_) { face_detected_publisher_->on_deactivate(); }
  return CallbackReturn::SUCCESS;
}

// Optional: on_cleanup. Enable the declaration in the header before using this definition.
// CallbackReturn Eval9ImageMonitorNode::on_cleanup(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_cleanup] called.");
//   // TODO: Release resources when the node is cleaned up.
//   face_detected_publisher_.reset();
//   image_raw_sub_.reset();
//   return CallbackReturn::SUCCESS;
// }

// Optional: on_shutdown. Enable the declaration in the header before using this definition.
// CallbackReturn Eval9ImageMonitorNode::on_shutdown(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_shutdown] called.");
//   // TODO: Implement shutdown handling.
//   return CallbackReturn::SUCCESS;
// }

// Optional: on_error. Enable the declaration in the header before using this definition.
// CallbackReturn Eval9ImageMonitorNode::on_error(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_error] called.");
//   // TODO: Implement error recovery or safe-stop handling.
//   return CallbackReturn::SUCCESS;
// }

// ============================================================
// Topic callbacks
// ============================================================

void Eval9ImageMonitorNode::image_raw_callback(const sensor_msgs::msg::Image::SharedPtr msg)
{
  // Subscribe Topic: camera/image_raw
  // Type: sensor_msgs/msg/Image
  // Description: Camera RGB image
  // TODO: Use the received message to implement this node's behavior.
  // Note: This callback is called each time a message arrives on the subscribed topic.
  (void)msg;
}

}  // namespace eval9_image_monitor_cpp_pkg
