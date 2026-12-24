#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "reg4_server_cpp_pkg/reg4_server_cpp_node.hpp"

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<reg4_server_cpp_pkg::Reg4ServerCppNode>();
  rclcpp::spin(node->get_node_base_interface());
  rclcpp::shutdown();
  return 0;
}
