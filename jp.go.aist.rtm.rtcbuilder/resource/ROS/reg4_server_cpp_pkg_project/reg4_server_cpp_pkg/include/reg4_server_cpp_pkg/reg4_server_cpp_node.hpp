#ifndef REG4_SERVER_CPP_PKG__REG4_SERVER_CPP_NODE_HPP_
#define REG4_SERVER_CPP_PKG__REG4_SERVER_CPP_NODE_HPP_

#include "std_msgs/msg/string.hpp"
#include "std_srvs/srv/trigger.hpp"
#include "example_interfaces/action/fibonacci.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "rclcpp_lifecycle/lifecycle_publisher.hpp"
#include <future>
#include <memory>
#include <string>
#include <vector>

namespace reg4_server_cpp_pkg
{

class Reg4ServerCppNode : public rclcpp_lifecycle::LifecycleNode
{
public:
  using Fibonacci = example_interfaces::action::Fibonacci;
  using GoalHandleFibonacci = rclcpp_action::ServerGoalHandle<Fibonacci>;

  explicit Reg4ServerCppNode(const rclcpp::NodeOptions & options = rclcpp::NodeOptions());
  ~Reg4ServerCppNode() override = default;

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

  rclcpp_lifecycle::LifecyclePublisher<std_msgs::msg::String>::SharedPtr status_publisher_;

  // ============================================================
  // Service handles and callbacks
  // ============================================================

  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr reset_srv_;
  void handle_reset(const std::shared_ptr<std_srvs::srv::Trigger::Request> request, std::shared_ptr<std_srvs::srv::Trigger::Response> response);

  // ============================================================
  // Action handles and callbacks
  // ============================================================

  rclcpp_action::Server<Fibonacci>::SharedPtr fibonacci_server_;
  rclcpp_action::GoalResponse handle_goal_fibonacci(const rclcpp_action::GoalUUID & uuid, std::shared_ptr<const Fibonacci::Goal> goal);
  rclcpp_action::CancelResponse handle_cancel_fibonacci(const std::shared_ptr<GoalHandleFibonacci> goal_handle);
  void handle_accepted_fibonacci(const std::shared_ptr<GoalHandleFibonacci> goal_handle);
  void execute_fibonacci(const std::shared_ptr<GoalHandleFibonacci> goal_handle);

};

}  // namespace reg4_server_cpp_pkg

#endif  // REG4_SERVER_CPP_PKG__REG4_SERVER_CPP_NODE_HPP_
