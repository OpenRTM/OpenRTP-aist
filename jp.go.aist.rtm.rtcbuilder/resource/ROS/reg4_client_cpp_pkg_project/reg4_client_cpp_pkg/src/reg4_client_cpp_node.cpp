#include "reg4_client_cpp_pkg/reg4_client_cpp_node.hpp"

#include <chrono>
#include <functional>
#include <future>
#include <thread>

using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

namespace reg4_client_cpp_pkg
{

Reg4ClientCppNode::Reg4ClientCppNode(const rclcpp::NodeOptions & options)
: rclcpp_lifecycle::LifecycleNode("reg4_client_cpp_node", options)
{
  RCLCPP_INFO(this->get_logger(), "[Constructor] Node created.");
}

// ============================================================
// Lifecycle callbacks
// ============================================================

CallbackReturn Reg4ClientCppNode::on_configure(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_configure] called.");
  // TODO: Implement initialization required for this lifecycle transition.
  status_sub_ = this->create_subscription<std_msgs::msg::String>("robot/status", rclcpp::QoS(10).reliable(), std::bind(&Reg4ClientCppNode::subscribe_callback, this, std::placeholders::_1));
  reset_client_ = this->create_client<std_srvs::srv::Trigger>("robot/reset");
  fibonacci_client_ = rclcpp_action::create_client<Fibonacci>(this, "robot/fibonacci");
  return CallbackReturn::SUCCESS;
}

CallbackReturn Reg4ClientCppNode::on_activate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_activate] called.");
  // TODO: Start processing required while the node is active.
  return CallbackReturn::SUCCESS;
}

CallbackReturn Reg4ClientCppNode::on_deactivate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_deactivate] called.");
  // TODO: Stop processing before returning to the inactive state.
  return CallbackReturn::SUCCESS;
}

// Optional: on_cleanup. Enable the declaration in the header before using this definition.
// CallbackReturn Reg4ClientCppNode::on_cleanup(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_cleanup] called.");
//   // TODO: Release resources when the node is cleaned up.
//   status_sub_.reset();
//   reset_client_.reset();
//   fibonacci_client_.reset();
//   return CallbackReturn::SUCCESS;
// }

// Optional: on_shutdown. Enable the declaration in the header before using this definition.
// CallbackReturn Reg4ClientCppNode::on_shutdown(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_shutdown] called.");
//   // TODO: Implement shutdown handling.
//   return CallbackReturn::SUCCESS;
// }

// Optional: on_error. Enable the declaration in the header before using this definition.
// CallbackReturn Reg4ClientCppNode::on_error(const rclcpp_lifecycle::State &)
// {
//   RCLCPP_INFO(this->get_logger(), "[on_error] called.");
//   // TODO: Implement error recovery or safe-stop handling.
//   return CallbackReturn::SUCCESS;
// }
// ============================================================
// Topic callbacks
// ============================================================

void Reg4ClientCppNode::subscribe_callback(const std_msgs::msg::String::SharedPtr msg)
{
  // Subscribe Topic: robot/status
  // Type: std_msgs/msg/String
  // Description: 
  // TODO: Use the received message to implement this node's behavior.
  // Note: This callback is called each time a message arrives on the subscribed topic.
  (void)msg;
}

// ============================================================
// Service callbacks and clients
// ============================================================

void Reg4ClientCppNode::call_reset_service()
{
  // Service Client: robot/reset
  // Type: std_srvs/srv/Trigger
  // Description: 
  // Service Client helper: create a request and send it asynchronously to the server.
  if (!reset_client_) {
    RCLCPP_WARN(this->get_logger(), "Service client is not configured.");
    return;
  }
  auto request = std::make_shared<std_srvs::srv::Trigger::Request>();
  // TODO: Call this helper at the appropriate time in your node logic.
  // TODO: Fill the request fields according to the selected service type.
  // Note: After filling the request, async_send_request() sends it to the service server.
  auto future = reset_client_->async_send_request(request);
  (void)future;
}


// ============================================================
// Action callbacks and clients
// ============================================================

void Reg4ClientCppNode::send_fibonacci_goal()
{
  // Action Client: robot/fibonacci
  // Type: example_interfaces/action/Fibonacci
  // Description: 
  // Action Client helper: create a goal and send it to the action server.
  if (!fibonacci_client_) {
    RCLCPP_WARN(this->get_logger(), "Action client is not configured.");
    return;
  }
  // TODO: Call this goal-sending helper at the appropriate time in your node logic.
  // Note: Goal fields differ by action type, so this generator does not set concrete values.
  // TODO: Create a goal, configure response / feedback / result callbacks, and send it.
  RCLCPP_WARN(this->get_logger(), "Goal send skeleton is disabled. Implement goal send code before use.");
  return;
}

void Reg4ClientCppNode::fibonacci_action_response(rclcpp_action::ClientGoalHandle<Fibonacci>::SharedPtr goal_handle)
{
  // Action Client: robot/fibonacci
  // Type: example_interfaces/action/Fibonacci
  // Description: 
  if (!goal_handle) {
    RCLCPP_ERROR(this->get_logger(), "Goal rejected");
    return;
  }
  RCLCPP_INFO(this->get_logger(), "Goal accepted");
}

void Reg4ClientCppNode::fibonacci_action_feedback(rclcpp_action::ClientGoalHandle<Fibonacci>::SharedPtr, const std::shared_ptr<const Fibonacci::Feedback> feedback)
{
  // Action Client: robot/fibonacci
  // Type: example_interfaces/action/Fibonacci
  // Description: 
  // TODO: Use feedback data as needed.
  (void)feedback;
}

void Reg4ClientCppNode::fibonacci_action_result(const rclcpp_action::ClientGoalHandle<Fibonacci>::WrappedResult & result)
{
  // Action Client: robot/fibonacci
  // Type: example_interfaces/action/Fibonacci
  // Description: 
  // TODO: Use result data as needed.
  (void)result;
}


}  // namespace reg4_client_cpp_pkg
