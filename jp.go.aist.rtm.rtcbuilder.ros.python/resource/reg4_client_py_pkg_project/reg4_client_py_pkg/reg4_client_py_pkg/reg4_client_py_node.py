import rclpy

from example_interfaces.action import Fibonacci
from rclpy.action import ActionClient
from rclpy.executors import MultiThreadedExecutor
from rclpy.lifecycle import LifecycleNode, State, TransitionCallbackReturn
from rclpy.qos import QoSHistoryPolicy, QoSProfile, QoSReliabilityPolicy
from std_msgs.msg import String
from std_srvs.srv import Trigger


class Reg4ClientPyNode(LifecycleNode):
    def __init__(self, node_name: str, **kwargs):
        super().__init__(node_name, **kwargs)
        self.get_logger().info("[Constructor] Node created.")
        self.status_sub = None
        self.reset_client = None
        self.fibonacci_client = None


    # ============================================================
    # Lifecycle callbacks
    # ============================================================

    def on_configure(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_configure] called.')
        # TODO: Implement initialization required for this lifecycle transition.
        self.status_sub = self.create_subscription(String, 'robot/status', self.status_callback, QoSProfile(depth=10, reliability=QoSReliabilityPolicy.RELIABLE, history=QoSHistoryPolicy.KEEP_LAST))
        self.reset_client = self.create_client(Trigger, 'robot/reset')
        self.fibonacci_client = ActionClient(self, Fibonacci, 'robot/fibonacci')
        return TransitionCallbackReturn.SUCCESS

    def on_activate(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_activate] called.')
        # TODO: Start processing required while the node is active.
        super().on_activate(state)
        return TransitionCallbackReturn.SUCCESS

    def on_deactivate(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_deactivate] called.')
        # TODO: Stop processing before returning to the inactive state.
        super().on_deactivate(state)
        return TransitionCallbackReturn.SUCCESS

    # Optional: on_cleanup. Uncomment this block to use it.
    # def on_cleanup(self, state: State) -> TransitionCallbackReturn:
    #     self.get_logger().info('[on_cleanup] called.')
    #     # TODO: Release resources when the node is cleaned up.
    #     if self.status_sub is not None:
    #         self.destroy_subscription(self.status_sub)
    #         self.status_sub = None
    #     if self.reset_client is not None:
    #         self.destroy_client(self.reset_client)
    #         self.reset_client = None
    #     if self.fibonacci_client is not None:
    #         self.fibonacci_client.destroy()
    #         self.fibonacci_client = None
    #     return TransitionCallbackReturn.SUCCESS

    # Optional: on_shutdown. Uncomment this block to use it.
    # def on_shutdown(self, state: State) -> TransitionCallbackReturn:
    #     self.get_logger().info('[on_shutdown] called.')
    #     # TODO: Implement shutdown handling.
    #     return TransitionCallbackReturn.SUCCESS

    # Optional: on_error. Uncomment this block to use it.
    # def on_error(self, state: State) -> TransitionCallbackReturn:
    #     self.get_logger().info('[on_error] called.')
    #     # TODO: Implement error recovery or safe-stop handling.
    #     return TransitionCallbackReturn.SUCCESS

    # ============================================================
    # Topic callbacks
    # ============================================================

    def status_callback(self, msg):
        # Subscribe Topic: robot/status
        # Type: std_msgs/msg/String
        # Description: 
        # TODO: Use the received message to implement this node's behavior.
        # Note: This callback is called each time a message arrives on the subscribed topic.
        pass

    # ============================================================
    # Service callbacks and clients
    # ============================================================

    def call_reset(self):
        # Service Client: robot/reset
        # Type: std_srvs/srv/Trigger
        # Description: 
        # Service Client helper: create a request and send it asynchronously to the server.
        request = Trigger.Request()

        # TODO: Call this helper at the appropriate time in your node logic.
        # TODO: Fill the request fields according to the selected service type.
        # Note: After filling the request, call_async() sends it to the service server.

        return self.reset_client.call_async(request)


    # ============================================================
    # Action callbacks and clients
    # ============================================================

    def send_fibonacci_goal(self):
        # Action Client: robot/fibonacci
        # Type: example_interfaces/action/Fibonacci
        # Description: 
        # Action Client helper: create a goal and send it to the action server.
        # TODO: Call this goal-sending helper at the appropriate time in your node logic.
        # Note: Goal fields differ by action type, so this generator does not set concrete values.
        # TODO: Create a goal, configure response / feedback / result callbacks, and send it.
        self.get_logger().warning('Goal send skeleton is disabled. Implement goal send code before use.')
        return None

    def fibonacci_action_response(self, future):
        # Action Client: robot/fibonacci
        # Type: example_interfaces/action/Fibonacci
        # Description: 
        goal_handle = future.result()
        if not goal_handle.accepted:
            self.get_logger().error('Goal rejected')
            return
        result_future = goal_handle.get_result_async()
        result_future.add_done_callback(self.fibonacci_action_result)

    def fibonacci_action_feedback(self, feedback_msg):
        # Action Client: robot/fibonacci
        # Type: example_interfaces/action/Fibonacci
        # Description: 
        # TODO: Use feedback data as needed.
        pass

    def fibonacci_action_result(self, future):
        # Action Client: robot/fibonacci
        # Type: example_interfaces/action/Fibonacci
        # Description: 
        # TODO: Use result data as needed.
        pass


def main(args=None):
    rclpy.init(args=args)
    node_instance = Reg4ClientPyNode('reg4_client_py_node')
    executor = MultiThreadedExecutor()
    executor.add_node(node_instance)
    try:
        executor.spin()
    except KeyboardInterrupt:
        pass
    finally:
        node_instance.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
