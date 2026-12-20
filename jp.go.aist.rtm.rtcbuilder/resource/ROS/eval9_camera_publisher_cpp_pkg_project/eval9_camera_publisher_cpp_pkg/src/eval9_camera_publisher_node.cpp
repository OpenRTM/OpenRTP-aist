#include "eval9_camera_publisher_cpp_pkg/eval9_camera_publisher_node.hpp"

#include <chrono>
#include <functional>
#include <future>
#include <thread>

using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

namespace eval9_camera_publisher_cpp_pkg
{

Eval9CameraPublisherNode::Eval9CameraPublisherNode(const rclcpp::NodeOptions & options)
: rclcpp_lifecycle::LifecycleNode("eval9_camera_publisher_node", options)
{
  RCLCPP_INFO(this->get_logger(), "[Constructor] Node created.");
  declare_parameters();
}

// ============================================================
// Parameter handling
// ============================================================

void Eval9CameraPublisherNode::declare_parameters()
{
  rcl_interfaces::msg::ParameterDescriptor desc_camera_index;
  desc_camera_index.description = "";
  desc_camera_index.read_only = true;
  this->declare_parameter("camera_index", 0, desc_camera_index);
  rcl_interfaces::msg::ParameterDescriptor desc_image_width;
  desc_image_width.description = "";
  desc_image_width.read_only = true;
  this->declare_parameter("image_width", 640, desc_image_width);
  rcl_interfaces::msg::ParameterDescriptor desc_image_height;
  desc_image_height.description = "";
  desc_image_height.read_only = true;
  this->declare_parameter("image_height", 480, desc_image_height);
  rcl_interfaces::msg::ParameterDescriptor desc_frame_id;
  desc_frame_id.description = "";
  desc_frame_id.read_only = true;
  this->declare_parameter("frame_id", std::string("camera"), desc_frame_id);
  param_cb_handle_ = this->add_on_set_parameters_callback(std::bind(&Eval9CameraPublisherNode::on_set_parameters, this, std::placeholders::_1));
}

rcl_interfaces::msg::SetParametersResult Eval9CameraPublisherNode::on_set_parameters(const std::vector<rclcpp::Parameter> & params)
{
  rcl_interfaces::msg::SetParametersResult result;
  result.successful = true;

  for (const auto & param : params) {
    if (param.get_name() == "camera_index") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const int value = param.as_int();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "image_width") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const int value = param.as_int();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "image_height") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const int value = param.as_int();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "frame_id") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const std::string value = param.as_string();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
  }
  return result;
}

// ============================================================
// Lifecycle callbacks
// ============================================================

CallbackReturn Eval9CameraPublisherNode::on_configure(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_configure] called.");
  // TODO: Implement initialization required for this lifecycle transition.
  // Publish Topic: camera/image_raw
  // Type: sensor_msgs/msg/Image
  // Description: Camera RGB image
  image_raw_publisher_ = this->create_publisher<sensor_msgs::msg::Image>("camera/image_raw", rclcpp::QoS(10).reliable());
  // Timer: capture_timer
  // Period: 0.1 sec
  // Callback: capture_timer_callback()
  // Description: Capture frame
  capture_timer_ = this->create_wall_timer(std::chrono::milliseconds(100), std::bind(&Eval9CameraPublisherNode::capture_timer_callback, this));
  capture_timer_->cancel();
  return CallbackReturn::SUCCESS;
}

CallbackReturn Eval9CameraPublisherNode::on_activate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_activate] called.");
  // TODO: Start processing required while the node is active.
  if (image_raw_publisher_) { image_raw_publisher_->on_activate(); }
  if (capture_timer_) { capture_timer_->reset(); }
  return CallbackReturn::SUCCESS;
}

CallbackReturn Eval9CameraPublisherNode::on_deactivate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_deactivate] called.");
  // TODO: Stop processing before returning to the inactive state.
  if (image_raw_publisher_) { image_raw_publisher_->on_deactivate(); }
  if (capture_timer_) { capture_timer_->cancel(); }
  return CallbackReturn::SUCCESS;
}

CallbackReturn Eval9CameraPublisherNode::on_cleanup(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_cleanup] called.");
  // TODO: Release resources when the node is cleaned up.
  image_raw_publisher_.reset();
  capture_timer_.reset();
  return CallbackReturn::SUCCESS;
}

// Optional: on_shutdown. Enable the declaration in the header before using this definition.
// CallbackReturn Eval9CameraPublisherNode::on_shutdown(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_shutdown] called.");
//   // TODO: Implement shutdown handling.
//   return CallbackReturn::SUCCESS;
// }

// Optional: on_error. Enable the declaration in the header before using this definition.
// CallbackReturn Eval9CameraPublisherNode::on_error(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_error] called.");
//   // TODO: Implement error recovery or safe-stop handling.
//   return CallbackReturn::SUCCESS;
// }

// ============================================================
// Timer callbacks
// ============================================================

void Eval9CameraPublisherNode::capture_timer_callback()
{
  // Timer: capture_timer
  // Period: 0.1 sec
  // Callback: capture_timer_callback()
  // Description: Capture frame
  // TODO: Implement the periodic behavior described above.
}

}  // namespace eval9_camera_publisher_cpp_pkg
