import rclpy

from rcl_interfaces.msg import ParameterDescriptor, SetParametersResult
from eval8_pose_controller_py_pkg_interfaces.action import MoveToPose
from rclpy.action import ActionClient
from rclpy.executors import MultiThreadedExecutor
from rclpy.lifecycle import LifecycleNode, State, TransitionCallbackReturn
from std_srvs.srv import Trigger


class MissionManagerNode(LifecycleNode):
    def __init__(self, node_name: str, **kwargs):
        super().__init__(node_name, **kwargs)
        self.get_logger().info("[Constructor] Node created.")
        self.start_mission_srv = None
        self.move_to_pose_client = None
        self._declare_parameters()

    # ============================================================
    # Parameter handling
    # ============================================================

    def _declare_parameters(self):
        desc_target_x = ParameterDescriptor(description='')
        self.declare_parameter('target_x', 2.0, desc_target_x)
        desc_target_y = ParameterDescriptor(description='')
        self.declare_parameter('target_y', 1.0, desc_target_y)
        desc_target_yaw = ParameterDescriptor(description='')
        self.declare_parameter('target_yaw', 0.0, desc_target_yaw)
        desc_goal_timeout_sec = ParameterDescriptor(description='')
        self.declare_parameter('goal_timeout_sec', 30.0, desc_goal_timeout_sec)
        self.add_on_set_parameters_callback(self._on_set_parameters)

    def _on_set_parameters(self, params):
        for param in params:
            if param.name == 'target_x':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'target_y':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'target_yaw':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'goal_timeout_sec':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
        return SetParametersResult(successful=True, reason='')

    # ============================================================
    # Lifecycle callbacks
    # ============================================================

    def on_configure(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_configure] called.')
        # TODO: Implement initialization required for this lifecycle transition.
        self.start_mission_srv = self.create_service(Trigger, 'start_mission', self.handle_start_mission)
        self.move_to_pose_client = ActionClient(self, MoveToPose, 'move_to_pose')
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

    def on_cleanup(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_cleanup] called.')
        # TODO: Release resources when the node is cleaned up.
        if self.start_mission_srv is not None:
            self.destroy_service(self.start_mission_srv)
            self.start_mission_srv = None
        if self.move_to_pose_client is not None:
            self.move_to_pose_client.destroy()
            self.move_to_pose_client = None
        return TransitionCallbackReturn.SUCCESS

    def on_shutdown(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_shutdown] called.')
        # TODO: Implement shutdown handling.
        return TransitionCallbackReturn.SUCCESS

    def on_error(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_error] called.')
        # TODO: Implement error recovery or safe-stop handling.
        return TransitionCallbackReturn.SUCCESS

    # ============================================================
    # Service callbacks and clients
    # ============================================================

    def handle_start_mission(self, request, response):
        # Service Server: start_mission
        # Type: std_srvs/srv/Trigger
        # Description: Start the configured move-to-pose mission.
        # TODO: Read the request and implement the service behavior.
        # TODO: Fill the response fields before returning.
        return response

    # ============================================================
    # Action callbacks and clients
    # ============================================================

    def send_move_to_pose_goal(self):
        # Action Client: move_to_pose
        # Type: eval8_pose_controller_py_pkg_interfaces/action/MoveToPose
        # Description: Send a target pose goal to the pose controller.
        # Action Client helper: create a goal and send it to the action server.
        # TODO: Call this goal-sending helper at the appropriate time in your node logic.
        # Note: Goal fields differ by action type, so this generator does not set concrete values.
        # TODO: Create a goal, configure response / feedback / result callbacks, and send it.
        self.get_logger().warning('Goal send skeleton is disabled. Implement goal send code before use.')
        return None

    def move_to_pose_action_response(self, future):
        # Action Client: move_to_pose
        # Type: eval8_pose_controller_py_pkg_interfaces/action/MoveToPose
        # Description: Send a target pose goal to the pose controller.
        goal_handle = future.result()
        if not goal_handle.accepted:
            self.get_logger().error('Goal rejected')
            return
        result_future = goal_handle.get_result_async()
        result_future.add_done_callback(self.move_to_pose_action_result)

    def move_to_pose_action_feedback(self, feedback_msg):
        # Action Client: move_to_pose
        # Type: eval8_pose_controller_py_pkg_interfaces/action/MoveToPose
        # Description: Send a target pose goal to the pose controller.
        # TODO: Use feedback data as needed.
        pass

    def move_to_pose_action_result(self, future):
        # Action Client: move_to_pose
        # Type: eval8_pose_controller_py_pkg_interfaces/action/MoveToPose
        # Description: Send a target pose goal to the pose controller.
        # TODO: Use result data as needed.
        pass


def main(args=None):
    rclpy.init(args=args)
    node_instance = MissionManagerNode('mission_manager_node')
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
