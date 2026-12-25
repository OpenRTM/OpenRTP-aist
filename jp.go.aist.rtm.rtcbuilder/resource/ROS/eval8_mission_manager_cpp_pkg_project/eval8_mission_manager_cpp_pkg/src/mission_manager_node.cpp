#include "eval8_mission_manager_cpp_pkg/mission_manager_node.hpp"

#include <chrono>
#include <functional>
#include <future>
#include <thread>

using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

namespace eval8_mission_manager_cpp_pkg
{

MissionManagerNode::MissionManagerNode(const rclcpp::NodeOptions & options)
: rclcpp_lifecycle::LifecycleNode("mission_manager_node", options)
{
  RCLCPP_INFO(this->get_logger(), "[Constructor] Node created.");
  declare_parameters();
}

// ============================================================
// Parameter handling
// ============================================================

void MissionManagerNode::declare_parameters()
{
  rcl_interfaces::msg::ParameterDescriptor desc_target_x;
  desc_target_x.description = "";
  this->declare_parameter("target_x", 2.0, desc_target_x);
  rcl_interfaces::msg::ParameterDescriptor desc_target_y;
  desc_target_y.description = "";
  this->declare_parameter("target_y", 1.0, desc_target_y);
  rcl_interfaces::msg::ParameterDescriptor desc_target_yaw;
  desc_target_yaw.description = "";
  this->declare_parameter("target_yaw", 0.0, desc_target_yaw);
  rcl_interfaces::msg::ParameterDescriptor desc_goal_timeout_sec;
  desc_goal_timeout_sec.description = "";
  this->declare_parameter("goal_timeout_sec", 30.0, desc_goal_timeout_sec);
  param_cb_handle_ = this->add_on_set_parameters_callback(std::bind(&MissionManagerNode::on_set_parameters, this, std::placeholders::_1));
}

rcl_interfaces::msg::SetParametersResult MissionManagerNode::on_set_parameters(const std::vector<rclcpp::Parameter> & params)
{
  rcl_interfaces::msg::SetParametersResult result;
  result.successful = true;

  for (const auto & param : params) {
    if (param.get_name() == "target_x") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const double value = param.as_double();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "target_y") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const double value = param.as_double();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "target_yaw") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const double value = param.as_double();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
    if (param.get_name() == "goal_timeout_sec") {
      // TODO: Update internal state when this parameter changes.
      // Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
      const double value = param.as_double();
      (void)value;
      // TODO: Store the parameter value in member variables or runtime settings as needed.
    }
  }

  return result;
}

// ============================================================
// Lifecycle callbacks
// ============================================================

CallbackReturn MissionManagerNode::on_configure(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_configure] called.");
  // TODO: Implement initialization required for this lifecycle transition.
  start_mission_srv_ = this->create_service<std_srvs::srv::Trigger>("start_mission", std::bind(&MissionManagerNode::handle_start_mission, this, std::placeholders::_1, std::placeholders::_2));
  move_to_pose_client_ = rclcpp_action::create_client<MoveToPose>(this, "move_to_pose");
  return CallbackReturn::SUCCESS;
}

CallbackReturn MissionManagerNode::on_activate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_activate] called.");
  // TODO: Start processing required while the node is active.
  return CallbackReturn::SUCCESS;
}

CallbackReturn MissionManagerNode::on_deactivate(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_deactivate] called.");
  // TODO: Stop processing before returning to the inactive state.
  return CallbackReturn::SUCCESS;
}

CallbackReturn MissionManagerNode::on_cleanup(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_cleanup] called.");
  // TODO: Release resources when the node is cleaned up.
  start_mission_srv_.reset();
  move_to_pose_client_.reset();
  return CallbackReturn::SUCCESS;
}

CallbackReturn MissionManagerNode::on_shutdown(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_shutdown] called.");
  // TODO: Implement shutdown handling.
  return CallbackReturn::SUCCESS;
}

CallbackReturn MissionManagerNode::on_error(const rclcpp_lifecycle::State &)
{
  RCLCPP_INFO(this->get_logger(), "[on_error] called.");
  // TODO: Implement error recovery or safe-stop handling.
  return CallbackReturn::SUCCESS;
}

// ============================================================
// Service callbacks and clients
// ============================================================

void MissionManagerNode::handle_start_mission(const std::shared_ptr<std_srvs::srv::Trigger::Request> request, std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
  // Service Server: start_mission
  // Type: std_srvs/srv/Trigger
  // Description: Start the configured move-to-pose mission.
  // TODO: Read the request and implement the service behavior.
  // TODO: Fill the response fields before returning.
  (void)request;
  (void)response;
}

// ============================================================
// Action callbacks and clients
// ============================================================

void MissionManagerNode::send_move_to_pose_goal()
{
  // Action Client: move_to_pose
  // Type: eval8_pose_controller_cpp_pkg_interfaces/action/MoveToPose
  // Description: Send a target pose goal to the pose controller.
  // Action Client helper: create a goal and send it to the action server.
  if (!move_to_pose_client_) {
    RCLCPP_WARN(this->get_logger(), "Action client is not configured.");
    return;
  }
  // TODO: Call this goal-sending helper at the appropriate time in your node logic.
  // Note: Goal fields differ by action type, so this generator does not set concrete values.
  // TODO: Create a goal, configure response / feedback / result callbacks, and send it.
  RCLCPP_WARN(this->get_logger(), "Goal send skeleton is disabled. Implement goal send code before use.");
  return;
}

void MissionManagerNode::move_to_pose_action_response(rclcpp_action::ClientGoalHandle<MoveToPose>::SharedPtr goal_handle)
{
  // Action Client: move_to_pose
  // Type: eval8_pose_controller_cpp_pkg_interfaces/action/MoveToPose
  // Description: Send a target pose goal to the pose controller.
  if (!goal_handle) {
    RCLCPP_ERROR(this->get_logger(), "Goal rejected");
    return;
  }
  RCLCPP_INFO(this->get_logger(), "Goal accepted");
}

void MissionManagerNode::move_to_pose_action_feedback(rclcpp_action::ClientGoalHandle<MoveToPose>::SharedPtr, const std::shared_ptr<const MoveToPose::Feedback> feedback)
{
  // Action Client: move_to_pose
  // Type: eval8_pose_controller_cpp_pkg_interfaces/action/MoveToPose
  // Description: Send a target pose goal to the pose controller.
  // TODO: Use feedback data as needed.
  (void)feedback;
}

void MissionManagerNode::move_to_pose_action_result(const rclcpp_action::ClientGoalHandle<MoveToPose>::WrappedResult & result)
{
  // Action Client: move_to_pose
  // Type: eval8_pose_controller_cpp_pkg_interfaces/action/MoveToPose
  // Description: Send a target pose goal to the pose controller.
  // TODO: Use result data as needed.
  (void)result;
}

}  // namespace eval8_mission_manager_cpp_pkg
