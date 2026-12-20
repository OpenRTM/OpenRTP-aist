import rclpy

from nav_msgs.msg import Odometry
from nav_msgs.msg import Path
from rcl_interfaces.msg import ParameterDescriptor, SetParametersResult
from rclpy.executors import MultiThreadedExecutor
from rclpy.lifecycle import LifecycleNode, State, TransitionCallbackReturn
from rclpy.qos import QoSHistoryPolicy, QoSProfile, QoSReliabilityPolicy
from geometry_msgs.msg import Twist
from std_srvs.srv import Trigger


class MobileBaseSimulatorNode(LifecycleNode):
    def __init__(self, node_name: str, **kwargs):
        super().__init__(node_name, **kwargs)
        self.get_logger().info("[Constructor] Node created.")
        self.odom_publisher = None
        self.robot_path_publisher = None
        self.cmd_vel_sub = None
        self.reset_pose_srv = None
        self._simulation_timer = None
        self._path_publish_timer = None
        self._declare_parameters()

    # ============================================================
    # Parameter handling
    # ============================================================

    def _declare_parameters(self):
        desc_initial_x = ParameterDescriptor(description='', read_only=True)
        self.declare_parameter('initial_x', 0.0, desc_initial_x)
        desc_initial_y = ParameterDescriptor(description='', read_only=True)
        self.declare_parameter('initial_y', 0.0, desc_initial_y)
        desc_initial_yaw = ParameterDescriptor(description='', read_only=True)
        self.declare_parameter('initial_yaw', 0.0, desc_initial_yaw)
        desc_cmd_vel_timeout_sec = ParameterDescriptor(description='')
        self.declare_parameter('cmd_vel_timeout_sec', 0.5, desc_cmd_vel_timeout_sec)
        desc_max_path_points = ParameterDescriptor(description='')
        self.declare_parameter('max_path_points', 1000, desc_max_path_points)
        desc_odom_frame_id = ParameterDescriptor(description='', read_only=True)
        self.declare_parameter('odom_frame_id', 'odom', desc_odom_frame_id)
        desc_base_frame_id = ParameterDescriptor(description='', read_only=True)
        self.declare_parameter('base_frame_id', 'base_link', desc_base_frame_id)
        self.add_on_set_parameters_callback(self._on_set_parameters)

    def _on_set_parameters(self, params):
        for param in params:
            if param.name == 'initial_x':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'initial_y':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'initial_yaw':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'cmd_vel_timeout_sec':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'max_path_points':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'odom_frame_id':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'base_frame_id':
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
        # Publish Topic: odom
        # Type: nav_msgs/msg/Odometry
        # Description: Publish the simulated robot pose and velocity.
        self.odom_publisher = self.create_lifecycle_publisher(Odometry, 'odom', QoSProfile(depth=10, reliability=QoSReliabilityPolicy.BEST_EFFORT, history=QoSHistoryPolicy.KEEP_LAST))
        # Publish Topic: robot_path
        # Type: nav_msgs/msg/Path
        # Description: Publish the simulated robot trajectory as a bounded path.
        self.robot_path_publisher = self.create_lifecycle_publisher(Path, 'robot_path', QoSProfile(depth=5, reliability=QoSReliabilityPolicy.RELIABLE, history=QoSHistoryPolicy.KEEP_LAST))
        self.cmd_vel_sub = self.create_subscription(Twist, 'cmd_vel', self.cmd_vel_callback, QoSProfile(depth=10, reliability=QoSReliabilityPolicy.RELIABLE, history=QoSHistoryPolicy.KEEP_LAST))
        self.reset_pose_srv = self.create_service(Trigger, 'reset_pose', self.handle_reset_pose)
        # Timer: simulation_timer
        # Period: 0.02 sec
        # Callback: simulation_timer_callback()
        # Description: Integrate the latest velocity command and publish simulated odometry.
        self._simulation_timer = self.create_timer(0.02, self.simulation_timer_callback)
        self._simulation_timer.cancel()
        # Timer: path_publish_timer
        # Period: 0.2 sec
        # Callback: path_publish_timer_callback()
        # Description: Publish the accumulated simulated robot path.
        self._path_publish_timer = self.create_timer(0.2, self.path_publish_timer_callback)
        self._path_publish_timer.cancel()
        return TransitionCallbackReturn.SUCCESS

    def on_activate(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_activate] called.')
        # TODO: Start processing required while the node is active.
        super().on_activate(state)
        if self._simulation_timer is not None:
            self._simulation_timer.reset()
        if self._path_publish_timer is not None:
            self._path_publish_timer.reset()
        return TransitionCallbackReturn.SUCCESS

    def on_deactivate(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_deactivate] called.')
        # TODO: Stop processing before returning to the inactive state.
        if self._simulation_timer is not None:
            self._simulation_timer.cancel()
        if self._path_publish_timer is not None:
            self._path_publish_timer.cancel()
        super().on_deactivate(state)
        return TransitionCallbackReturn.SUCCESS

    def on_cleanup(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_cleanup] called.')
        # TODO: Release resources when the node is cleaned up.
        if self._simulation_timer is not None:
            self.destroy_timer(self._simulation_timer)
            self._simulation_timer = None
        if self._path_publish_timer is not None:
            self.destroy_timer(self._path_publish_timer)
            self._path_publish_timer = None
        if self.odom_publisher is not None:
            self.destroy_publisher(self.odom_publisher)
            self.odom_publisher = None
        if self.robot_path_publisher is not None:
            self.destroy_publisher(self.robot_path_publisher)
            self.robot_path_publisher = None
        if self.cmd_vel_sub is not None:
            self.destroy_subscription(self.cmd_vel_sub)
            self.cmd_vel_sub = None
        if self.reset_pose_srv is not None:
            self.destroy_service(self.reset_pose_srv)
            self.reset_pose_srv = None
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
    # Topic callbacks
    # ============================================================

    def cmd_vel_callback(self, msg):
        # Subscribe Topic: cmd_vel
        # Type: geometry_msgs/msg/Twist
        # Description: Receive linear and angular velocity commands.
        # TODO: Use the received message to implement this node's behavior.
        # Note: This callback is called each time a message arrives on the subscribed topic.
        pass

    # ============================================================
    # Service callbacks and clients
    # ============================================================

    def handle_reset_pose(self, request, response):
        # Service Server: reset_pose
        # Type: std_srvs/srv/Trigger
        # Description: Reset the simulated robot pose and trajectory.
        # TODO: Read the request and implement the service behavior.
        # TODO: Fill the response fields before returning.
        return response

    # ============================================================
    # Timer callbacks
    # ============================================================

    def simulation_timer_callback(self):
        # Timer: simulation_timer
        # Period: 0.02 sec
        # Callback: simulation_timer_callback()
        # Description: Integrate the latest velocity command and publish simulated odometry.
        # TODO: Implement the periodic behavior described above.
        pass

    def path_publish_timer_callback(self):
        # Timer: path_publish_timer
        # Period: 0.2 sec
        # Callback: path_publish_timer_callback()
        # Description: Publish the accumulated simulated robot path.
        # TODO: Implement the periodic behavior described above.
        pass


def main(args=None):
    rclpy.init(args=args)
    node_instance = MobileBaseSimulatorNode('mobile_base_simulator_node')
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
