#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "eval8_mission_manager_cpp_pkg/mission_manager_node.hpp"

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<eval8_mission_manager_cpp_pkg::MissionManagerNode>();
  rclcpp::spin(node->get_node_base_interface());
  rclcpp::shutdown();
  return 0;
}
