#include "reg4_server_cpp_pkg/reg4_server_cpp_node.hpp"

#include <chrono>
#include <functional>
#include <future>
#include <thread>

using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

namespace reg4_server_cpp_pkg
{

Reg4ServerCppNode::Reg4ServerCppNode(const rclcpp::NodeOptions & options)
: rclcpp_lifecycle::LifecycleNode("reg4_server_cpp_node", options)
{
  RCLCPP_INFO(this->get_logger(), "[Constructor] Node created.");
}

// ============================================================
// Lifecycle callbacks
// ============================================================

CallbackReturn Reg4ServerCppNode::on_configure(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_configure] called.");
  // TODO: Implement initialization required for this lifecycle transition.
  // Publish Topic: robot/status
  // Type: std_msgs/msg/String
  // Description: 
  status_publisher_ = this->create_publisher<std_msgs::msg::String>("robot/status", rclcpp::QoS(10).reliable());
  reset_srv_ = this->create_service<std_srvs::srv::Trigger>("robot/reset", std::bind(&Reg4ServerCppNode::handle_reset, this, std::placeholders::_1, std::placeholders::_2));
  fibonacci_server_ = rclcpp_action::create_server<Fibonacci>(this, "robot/fibonacci", std::bind(&Reg4ServerCppNode::handle_goal_fibonacci, this, std::placeholders::_1, std::placeholders::_2), std::bind(&Reg4ServerCppNode::handle_cancel_fibonacci, this, std::placeholders::_1), std::bind(&Reg4ServerCppNode::handle_accepted_fibonacci, this, std::placeholders::_1));
  return CallbackReturn::SUCCESS;
}

CallbackReturn Reg4ServerCppNode::on_activate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_activate] called.");
  // TODO: Start processing required while the node is active.
  if (status_publisher_) { status_publisher_->on_activate(); }
  return CallbackReturn::SUCCESS;
}

CallbackReturn Reg4ServerCppNode::on_deactivate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_deactivate] called.");
  // TODO: Stop processing before returning to the inactive state.
  if (status_publisher_) { status_publisher_->on_deactivate(); }
  return CallbackReturn::SUCCESS;
}

// Optional: on_cleanup. Enable the declaration in the header before using this definition.
// CallbackReturn Reg4ServerCppNode::on_cleanup(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_cleanup] called.");
//   // TODO: Release resources when the node is cleaned up.
//   status_publisher_.reset();
//   reset_srv_.reset();
//   fibonacci_server_.reset();
//   return CallbackReturn::SUCCESS;
// }

// Optional: on_shutdown. Enable the declaration in the header before using this definition.
// CallbackReturn Reg4ServerCppNode::on_shutdown(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_shutdown] called.");
//   // TODO: Implement shutdown handling.
//   return CallbackReturn::SUCCESS;
// }

// Optional: on_error. Enable the declaration in the header before using this definition.
// CallbackReturn Reg4ServerCppNode::on_error(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_error] called.");
//   // TODO: Implement error recovery or safe-stop handling.
//   return CallbackReturn::SUCCESS;
// }
// ============================================================
// Service callbacks and clients
// ============================================================


void Reg4ServerCppNode::handle_reset(const std::shared_ptr<std_srvs::srv::Trigger::Request> request, std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
  // Service Server: robot/reset
  // Type: std_srvs/srv/Trigger
  // Description: 
  // TODO: Read the request and implement the service behavior.
  // TODO: Fill the response fields before returning.
  (void)request;
  (void)response;
}

// ============================================================
// Action callbacks and clients
// ============================================================

rclcpp_action::GoalResponse Reg4ServerCppNode::handle_goal_fibonacci(const rclcpp_action::GoalUUID & uuid, std::shared_ptr<const Fibonacci::Goal> goal)
{
  // Action Server: robot/fibonacci
  // Type: example_interfaces/action/Fibonacci
  // Description: 
  (void)uuid;
  (void)goal;
  return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

rclcpp_action::CancelResponse Reg4ServerCppNode::handle_cancel_fibonacci(const std::shared_ptr<GoalHandleFibonacci> goal_handle)
{
  // Action Server: robot/fibonacci
  // Type: example_interfaces/action/Fibonacci
  // Description: 
  (void)goal_handle;
  return rclcpp_action::CancelResponse::ACCEPT;
}

void Reg4ServerCppNode::handle_accepted_fibonacci(const std::shared_ptr<GoalHandleFibonacci> goal_handle)
{
  // Action Server: robot/fibonacci
  // Type: example_interfaces/action/Fibonacci
  // Description: 
  std::thread{std::bind(&Reg4ServerCppNode::execute_fibonacci, this, std::placeholders::_1), goal_handle}.detach();
}

void Reg4ServerCppNode::execute_fibonacci(const std::shared_ptr<GoalHandleFibonacci> goal_handle)
{
  // Action Server: robot/fibonacci
  // Type: example_interfaces/action/Fibonacci
  // Description: 
  const auto goal = goal_handle->get_goal();
  auto result = std::make_shared<Fibonacci::Result>();

  // TODO: Read the goal and implement the action execution logic.
  // TODO: Set feedback and result fields as needed.
  (void)goal;

  goal_handle->succeed(result);
}


}  // namespace reg4_server_cpp_pkg
