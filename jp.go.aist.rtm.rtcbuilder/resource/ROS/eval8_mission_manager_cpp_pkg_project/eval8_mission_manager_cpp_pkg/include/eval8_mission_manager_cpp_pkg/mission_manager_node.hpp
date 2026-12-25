#ifndef EVAL8_MISSION_MANAGER_CPP_PKG__MISSION_MANAGER_NODE_HPP_
#define EVAL8_MISSION_MANAGER_CPP_PKG__MISSION_MANAGER_NODE_HPP_

#include "std_srvs/srv/trigger.hpp"
#include "eval8_pose_controller_cpp_pkg_interfaces/action/move_to_pose.hpp"
#include "rcl_interfaces/msg/floating_point_range.hpp"
#include "rcl_interfaces/msg/integer_range.hpp"
#include "rcl_interfaces/msg/parameter_descriptor.hpp"
#include "rcl_interfaces/msg/set_parameters_result.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include <future>
#include <memory>
#include <string>
#include <vector>

namespace eval8_mission_manager_cpp_pkg
{

class MissionManagerNode : public rclcpp_lifecycle::LifecycleNode
{
public:
  using MoveToPose = eval8_pose_controller_cpp_pkg_interfaces::action::MoveToPose;

  explicit MissionManagerNode(const rclcpp::NodeOptions & options = rclcpp::NodeOptions());
  ~MissionManagerNode() override = default;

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

  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_shutdown(const rclcpp_lifecycle::State & state) override;

  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_error(const rclcpp_lifecycle::State & state) override;

private:
  // ============================================================
  // Parameter handling
  // ============================================================

  void declare_parameters();
  rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr param_cb_handle_;
  rcl_interfaces::msg::SetParametersResult on_set_parameters(const std::vector<rclcpp::Parameter> & params);

  // ============================================================
  // Service handles and callbacks
  // ============================================================

  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr start_mission_srv_;
  void handle_start_mission(const std::shared_ptr<std_srvs::srv::Trigger::Request> request, std::shared_ptr<std_srvs::srv::Trigger::Response> response);

  // ============================================================
  // Action handles and callbacks
  // ============================================================

  rclcpp_action::Client<MoveToPose>::SharedPtr move_to_pose_client_;
  void send_move_to_pose_goal();
  void move_to_pose_action_response(rclcpp_action::ClientGoalHandle<MoveToPose>::SharedPtr goal_handle);
  void move_to_pose_action_feedback(rclcpp_action::ClientGoalHandle<MoveToPose>::SharedPtr, const std::shared_ptr<const MoveToPose::Feedback> feedback);
  void move_to_pose_action_result(const rclcpp_action::ClientGoalHandle<MoveToPose>::WrappedResult & result);

};

}  // namespace eval8_mission_manager_cpp_pkg

#endif  // EVAL8_MISSION_MANAGER_CPP_PKG__MISSION_MANAGER_NODE_HPP_
