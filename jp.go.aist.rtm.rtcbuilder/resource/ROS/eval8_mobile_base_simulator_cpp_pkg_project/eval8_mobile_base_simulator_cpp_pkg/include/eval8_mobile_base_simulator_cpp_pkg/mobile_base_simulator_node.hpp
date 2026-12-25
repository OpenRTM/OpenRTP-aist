#ifndef EVAL8_MOBILE_BASE_SIMULATOR_CPP_PKG__MOBILE_BASE_SIMULATOR_NODE_HPP_
#define EVAL8_MOBILE_BASE_SIMULATOR_CPP_PKG__MOBILE_BASE_SIMULATOR_NODE_HPP_

#include "nav_msgs/msg/odometry.hpp"
#include "nav_msgs/msg/path.hpp"
#include "std_srvs/srv/trigger.hpp"
#include "rcl_interfaces/msg/floating_point_range.hpp"
#include "rcl_interfaces/msg/integer_range.hpp"
#include "rcl_interfaces/msg/parameter_descriptor.hpp"
#include "rcl_interfaces/msg/set_parameters_result.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "rclcpp_lifecycle/lifecycle_publisher.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <future>
#include <memory>
#include <string>
#include <vector>

namespace eval8_mobile_base_simulator_cpp_pkg
{

class MobileBaseSimulatorNode : public rclcpp_lifecycle::LifecycleNode
{
public:

  explicit MobileBaseSimulatorNode(const rclcpp::NodeOptions & options = rclcpp::NodeOptions());
  ~MobileBaseSimulatorNode() override = default;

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
  // Topic handles and callbacks
  // ============================================================

  rclcpp_lifecycle::LifecyclePublisher<nav_msgs::msg::Odometry>::SharedPtr odom_publisher_;
  rclcpp_lifecycle::LifecyclePublisher<nav_msgs::msg::Path>::SharedPtr robot_path_publisher_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub_;
  void cmd_vel_callback(const geometry_msgs::msg::Twist::SharedPtr msg);

  // ============================================================
  // Service handles and callbacks
  // ============================================================

  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr reset_pose_srv_;
  void handle_reset_pose(const std::shared_ptr<std_srvs::srv::Trigger::Request> request, std::shared_ptr<std_srvs::srv::Trigger::Response> response);

  // ============================================================
  // Timer handles and callbacks
  // ============================================================

  /*!
   * Integrate the latest velocity command and publish simulated odometry.
   */
  rclcpp::TimerBase::SharedPtr simulation_timer_;
  void simulation_timer_callback();
  /*!
   * Publish the accumulated simulated robot path.
   */
  rclcpp::TimerBase::SharedPtr path_publish_timer_;
  void path_publish_timer_callback();
};

}  // namespace eval8_mobile_base_simulator_cpp_pkg

#endif  // EVAL8_MOBILE_BASE_SIMULATOR_CPP_PKG__MOBILE_BASE_SIMULATOR_NODE_HPP_
