#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "eval9_camera_publisher_cpp_pkg/eval9_camera_publisher_node.hpp"

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<eval9_camera_publisher_cpp_pkg::Eval9CameraPublisherNode>();
  rclcpp::spin(node->get_node_base_interface());
  rclcpp::shutdown();
  return 0;
}
