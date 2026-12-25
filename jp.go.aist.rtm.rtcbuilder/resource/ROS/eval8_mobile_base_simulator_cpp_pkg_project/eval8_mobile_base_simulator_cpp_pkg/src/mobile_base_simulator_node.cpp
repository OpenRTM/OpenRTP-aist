#include "eval8_mobile_base_simulator_cpp_pkg/mobile_base_simulator_node.hpp"

#include <chrono>
#include <functional>
#include <future>
#include <thread>

using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

namespace eval8_mobile_base_simulator_cpp_pkg
{

MobileBaseSimulatorNode::MobileBaseSimulatorNode(const rclcpp::NodeOptions & options)
: rclcpp_lifecycle::LifecycleNode("mobile_base_simulator_node", options)
{
  RCLCPP_INFO(this->get_logger(), "[Constructor] Node created.");
  declare_parameters();
}

// ============================================================
// Parameter handling
// ============================================================

void MobileBaseSimulatorNode::declare_parameters()
{
  rcl_interfaces::msg::ParameterDescriptor desc_initial_x;
  desc_initial_x.description = "";
  desc_initial_x.read_only = true;
  this->declare_parameter("initial_x", 0.0, desc_initial_x);
  rcl_interfaces::msg::ParameterDescriptor desc_initial_y;
  desc_initial_y.description = "";
  desc_initial_y.read_only = true;
  this->declare_parameter("initial_y", 0.0, desc_initial_y);
  rcl_interfaces::msg::ParameterDescriptor desc_initial_yaw;
  desc_initial_yaw.description = "";
  desc_initial_yaw.read_only = true;
  this->declare_parameter("initial_yaw", 0.0, desc_initial_yaw);
  rcl_interfaces::msg::ParameterDescriptor desc_cmd_vel_timeout_sec;
  desc_cmd_vel_timeout_sec.description = "";
  this->declare_parameter("cmd_vel_timeout_sec", 0.5, desc_cmd_vel_timeout_sec);
  rcl_interfaces::msg::ParameterDescriptor desc_max_path_points;
  desc_max_path_points.description = "";
  this->declare_parameter("max_path_points", 1000, desc_max_path_points);
  rcl_interfaces::msg::ParameterDescriptor desc_odom_frame_id;
  desc_odom_frame_id.description = "";
  desc_odom_frame_id.read_only = true;
  this->declare_parameter("odom_frame_id", std::string("odom"), desc_odom_frame_id);
  rcl_interfaces::msg::ParameterDescriptor desc_base_frame_id;
  desc_base_frame_id.description = "";
  desc_base_frame_id.read_only = true;
  this->declare_parameter("base_frame_id", std::string("base_link"), desc_base_frame_id);
  param_cb_handle_ = this->add_on_set_parameters_callback(std::bind(&MobileBaseSimulatorNode::on_set_parameters, this, std::placeholders::_1));
}

rcl_interfaces::msg::SetParametersResult MobileBaseSimulatorNode::on_set_parameters(const std::vector<rclcpp::Parameter> & params)
{
  rcl_interfaces::msg::SetParametersResult result;
  result.successful = true;

  for (const auto & param : params) {
    if (param.get_name() == "initial_x") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const double value = param.as_double();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "initial_y") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const double value = param.as_double();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "initial_yaw") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const double value = param.as_double();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "cmd_vel_timeout_sec") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const double value = param.as_double();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "max_path_points") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const int value = param.as_int();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "odom_frame_id") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const std::string value = param.as_string();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "base_frame_id") {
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

CallbackReturn MobileBaseSimulatorNode::on_configure(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_configure] called.");
  // TODO: Implement initialization required for this lifecycle transition.
  // Publish Topic: odom
  // Type: nav_msgs/msg/Odometry
  // Description: Publish the simulated robot pose and velocity.
  odom_publisher_ = this->create_publisher<nav_msgs::msg::Odometry>("odom", rclcpp::QoS(10).best_effort());
  // Publish Topic: robot_path
  // Type: nav_msgs/msg/Path
  // Description: Publish the simulated robot trajectory as a bounded path.
  robot_path_publisher_ = this->create_publisher<nav_msgs::msg::Path>("robot_path", rclcpp::QoS(5).reliable());
  cmd_vel_sub_ = this->create_subscription<geometry_msgs::msg::Twist>("cmd_vel", rclcpp::QoS(10).reliable(), std::bind(&MobileBaseSimulatorNode::cmd_vel_callback, this, std::placeholders::_1));
  reset_pose_srv_ = this->create_service<std_srvs::srv::Trigger>("reset_pose", std::bind(&MobileBaseSimulatorNode::handle_reset_pose, this, std::placeholders::_1, std::placeholders::_2));
  // Timer: simulation_timer
  // Period: 0.02 sec
  // Callback: simulation_timer_callback()
  // Description: Integrate the latest velocity command and publish simulated odometry.
  simulation_timer_ = this->create_wall_timer(std::chrono::milliseconds(20), std::bind(&MobileBaseSimulatorNode::simulation_timer_callback, this));
  simulation_timer_->cancel();
  // Timer: path_publish_timer
  // Period: 0.2 sec
  // Callback: path_publish_timer_callback()
  // Description: Publish the accumulated simulated robot path.
  path_publish_timer_ = this->create_wall_timer(std::chrono::milliseconds(200), std::bind(&MobileBaseSimulatorNode::path_publish_timer_callback, this));
  path_publish_timer_->cancel();
  return CallbackReturn::SUCCESS;
}

CallbackReturn MobileBaseSimulatorNode::on_activate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_activate] called.");
  // TODO: Start processing required while the node is active.
  if (odom_publisher_) { odom_publisher_->on_activate(); }
  if (robot_path_publisher_) { robot_path_publisher_->on_activate(); }
  if (simulation_timer_) { simulation_timer_->reset(); }
  if (path_publish_timer_) { path_publish_timer_->reset(); }
  return CallbackReturn::SUCCESS;
}

CallbackReturn MobileBaseSimulatorNode::on_deactivate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_deactivate] called.");
  // TODO: Stop processing before returning to the inactive state.
  if (odom_publisher_) { odom_publisher_->on_deactivate(); }
  if (robot_path_publisher_) { robot_path_publisher_->on_deactivate(); }
  if (simulation_timer_) { simulation_timer_->cancel(); }
  if (path_publish_timer_) { path_publish_timer_->cancel(); }
  return CallbackReturn::SUCCESS;
}

CallbackReturn MobileBaseSimulatorNode::on_cleanup(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_cleanup] called.");
  // TODO: Release resources when the node is cleaned up.
  odom_publisher_.reset();
  robot_path_publisher_.reset();
  cmd_vel_sub_.reset();
  reset_pose_srv_.reset();
  simulation_timer_.reset();
  path_publish_timer_.reset();
  return CallbackReturn::SUCCESS;
}

CallbackReturn MobileBaseSimulatorNode::on_shutdown(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_shutdown] called.");
  // TODO: Implement shutdown handling.
  return CallbackReturn::SUCCESS;
}

CallbackReturn MobileBaseSimulatorNode::on_error(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_error] called.");
  // TODO: Implement error recovery or safe-stop handling.
  return CallbackReturn::SUCCESS;
}

// ============================================================
// Topic callbacks
// ============================================================

void MobileBaseSimulatorNode::cmd_vel_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
{
  // Subscribe Topic: cmd_vel
  // Type: geometry_msgs/msg/Twist
  // Description: Receive linear and angular velocity commands.
  // TODO: Use the received message to implement this node's behavior.
  // Note: This callback is called each time a message arrives on the subscribed topic.
  (void)msg;
}

// ============================================================
// Service callbacks and clients
// ============================================================

void MobileBaseSimulatorNode::handle_reset_pose(const std::shared_ptr<std_srvs::srv::Trigger::Request> request, std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
  // Service Server: reset_pose
  // Type: std_srvs/srv/Trigger
  // Description: Reset the simulated robot pose and trajectory.
  // TODO: Read the request and implement the service behavior.
  // TODO: Fill the response fields before returning.
  (void)request;
  (void)response;
}

// ============================================================
// Timer callbacks
// ============================================================

void MobileBaseSimulatorNode::simulation_timer_callback()
{
  // Timer: simulation_timer
  // Period: 0.02 sec
  // Callback: simulation_timer_callback()
  // Description: Integrate the latest velocity command and publish simulated odometry.
  // TODO: Implement the periodic behavior described above.
}

void MobileBaseSimulatorNode::path_publish_timer_callback()
{
  // Timer: path_publish_timer
  // Period: 0.2 sec
  // Callback: path_publish_timer_callback()
  // Description: Publish the accumulated simulated robot path.
  // TODO: Implement the periodic behavior described above.
}

}  // namespace eval8_mobile_base_simulator_cpp_pkg
