#ifndef REG4_CLIENT_CPP_PKG__REG4_CLIENT_CPP_NODE_HPP_
#define REG4_CLIENT_CPP_PKG__REG4_CLIENT_CPP_NODE_HPP_

#include "std_srvs/srv/trigger.hpp"
#include "example_interfaces/action/fibonacci.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "std_msgs/msg/string.hpp"
#include <future>
#include <memory>
#include <string>
#include <vector>

namespace reg4_client_cpp_pkg
{

class Reg4ClientCppNode : public rclcpp_lifecycle::LifecycleNode
{
public:
  using Fibonacci = example_interfaces::action::Fibonacci;

  explicit Reg4ClientCppNode(const rclcpp::NodeOptions & options = rclcpp::NodeOptions());
  ~Reg4ClientCppNode() override = default;

  // ============================================================
  // Lifecycle callbacks
  // ============================================================

  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_configure(const rclcpp_lifecycle::State & state) override;

  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_activate(const rclcpp_lifecycle::State & state) override;

  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_deactivate(const rclcpp_lifecycle::State & state) override;

  // Optional: on_cleanup. Uncomment this declaration and the matching definition to use it.
  //   rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  //   on_cleanup(const rclcpp_lifecycle::State & state) override;

  // Optional: on_shutdown. Uncomment this declaration and the matching definition to use it.
  //   rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  //   on_shutdown(const rclcpp_lifecycle::State & state) override;

  // Optional: on_error. Uncomment this declaration and the matching definition to use it.
  //   rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  //   on_error(const rclcpp_lifecycle::State & state) override;

private:
  // ============================================================
  // Topic handles and callbacks
  // ============================================================

  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr status_sub_;
  void subscribe_callback(const std_msgs::msg::String::SharedPtr msg);

  // ============================================================
  // Service handles and callbacks
  // ============================================================

  rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr reset_client_;
  void call_reset_service();

  // ============================================================
  // Action handles and callbacks
  // ============================================================

  rclcpp_action::Client<Fibonacci>::SharedPtr fibonacci_client_;
  void send_fibonacci_goal();
  void fibonacci_action_response(rclcpp_action::ClientGoalHandle<Fibonacci>::SharedPtr goal_handle);
  void fibonacci_action_feedback(rclcpp_action::ClientGoalHandle<Fibonacci>::SharedPtr, const std::shared_ptr<const Fibonacci::Feedback> feedback);
  void fibonacci_action_result(const rclcpp_action::ClientGoalHandle<Fibonacci>::WrappedResult & result);

};

}  // namespace reg4_client_cpp_pkg

#endif  // REG4_CLIENT_CPP_PKG__REG4_CLIENT_CPP_NODE_HPP_
