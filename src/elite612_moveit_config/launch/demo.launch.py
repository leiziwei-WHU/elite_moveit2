from moveit_configs_utils import MoveItConfigsBuilder
from moveit_configs_utils.launches import generate_demo_launch
from launch_ros.actions import Node
from launch import LaunchDescription
import os
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    pkg_share = get_package_share_directory("elite612_moveit_config")
    config_dir = os.path.join(pkg_share, "config")
    ros2_controllers_file = os.path.join(config_dir, "ros2_controllers.yaml")

    moveit_config = (
        MoveItConfigsBuilder("cs", package_name="elite612_moveit_config")
        .trajectory_execution(file_path="config/moveit_controllers.yaml")
        .planning_scene_monitor(
            publish_robot_description=True, publish_robot_description_semantic=True
        )
        .planning_pipelines(
            pipelines=["ompl", "chomp", "pilz_industrial_motion_planner"]
        )
        .to_moveit_configs()
    )

    ros2_control_node = Node(
        package="controller_manager",
        executable="ros2_control_node",
        parameters=[
            os.path.join(config_dir, "cs.urdf.xacro"),  # robot_description
            ros2_controllers_file                        # ros2 controllers config
        ],
        output="screen",
    )

    return LaunchDescription([
        ros2_control_node,
        generate_demo_launch(moveit_config)
    ])
