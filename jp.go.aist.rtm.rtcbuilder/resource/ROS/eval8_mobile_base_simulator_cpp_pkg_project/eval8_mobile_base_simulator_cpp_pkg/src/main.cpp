#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "eval8_mobile_base_simulator_cpp_pkg/mobile_base_simulator_node.hpp"

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<eval8_mobile_base_simulator_cpp_pkg::MobileBaseSimulatorNode>();
  rclcpp::spin(node->get_node_base_interface());
  rclcpp::shutdown();
  return 0;
}
