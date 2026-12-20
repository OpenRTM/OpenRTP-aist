import rclpy

from sensor_msgs.msg import Image
from rcl_interfaces.msg import ParameterDescriptor, SetParametersResult
from rclpy.executors import MultiThreadedExecutor
from rclpy.lifecycle import LifecycleNode, State, TransitionCallbackReturn
from rclpy.qos import QoSHistoryPolicy, QoSProfile, QoSReliabilityPolicy


class Eval9CameraPublisherNode(LifecycleNode):
    def __init__(self, node_name: str, **kwargs):
        super().__init__(node_name, **kwargs)
        self.get_logger().info("[Constructor] Node created.")
        self.image_raw_publisher = None
        self._capture_timer = None
        self._declare_parameters()

    # ============================================================
    # Parameter handling
    # ============================================================

    def _declare_parameters(self):
        desc_camera_index = ParameterDescriptor(description='', read_only=True)
        self.declare_parameter('camera_index', 0, desc_camera_index)
        desc_image_width = ParameterDescriptor(description='', read_only=True)
        self.declare_parameter('image_width', 640, desc_image_width)
        desc_image_height = ParameterDescriptor(description='', read_only=True)
        self.declare_parameter('image_height', 480, desc_image_height)
        desc_frame_id = ParameterDescriptor(description='', read_only=True)
        self.declare_parameter('frame_id', 'camera', desc_frame_id)
        self.add_on_set_parameters_callback(self._on_set_parameters)

    def _on_set_parameters(self, params):
        for param in params:
            if param.name == 'camera_index':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'image_width':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'image_height':
                # TODO: Update internal state when this parameter changes.
                # Note: min / max / step are documentation metadata only. Add explicit validation here if needed.
                value = param.value
                # TODO: Store the parameter value in member variables or runtime settings as needed.
                _ = value
            if param.name == 'frame_id':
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
        """
        Camera RGB image
         - Type: 
         - Semantics: 
	     - Unit: 
         - Operation Cycle: 10 Hz
        """
        # Publish Topic: camera/image_raw
        # Type: sensor_msgs/msg/Image
        # Description: Camera RGB image
        self.image_raw_publisher = self.create_lifecycle_publisher(Image, 'camera/image_raw', QoSProfile(depth=10, reliability=QoSReliabilityPolicy.RELIABLE, history=QoSHistoryPolicy.KEEP_LAST))
        # Timer: capture_timer
        # Period: 0.1 sec
        # Callback: capture_timer_callback()
        # Description: Capture frame
        self._capture_timer = self.create_timer(0.1, self.capture_timer_callback)
        self._capture_timer.cancel()
        return TransitionCallbackReturn.SUCCESS

    def on_activate(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_activate] called.')
        # TODO: Start processing required while the node is active.
        super().on_activate(state)
        if self._capture_timer is not None:
            self._capture_timer.reset()
        return TransitionCallbackReturn.SUCCESS

    def on_deactivate(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_deactivate] called.')
        # TODO: Stop processing before returning to the inactive state.
        if self._capture_timer is not None:
            self._capture_timer.cancel()
        super().on_deactivate(state)
        return TransitionCallbackReturn.SUCCESS

    def on_cleanup(self, state: State) -> TransitionCallbackReturn:
        self.get_logger().info('[on_cleanup] called.')
        # TODO: Release resources when the node is cleaned up.
        if self._capture_timer is not None:
            self.destroy_timer(self._capture_timer)
            self._capture_timer = None
        if self.image_raw_publisher is not None:
            self.destroy_publisher(self.image_raw_publisher)
            self.image_raw_publisher = None
        return TransitionCallbackReturn.SUCCESS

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
    # Timer callbacks
    # ============================================================

    def capture_timer_callback(self):
        # Timer: capture_timer
        # Period: 0.1 sec
        # Callback: capture_timer_callback()
        # Description: Capture frame
        # TODO: Implement the periodic behavior described above.
        pass

def main(args=None):
    rclpy.init(args=args)
    node_instance = Eval9CameraPublisherNode('eval9_camera_publisher_node')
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
