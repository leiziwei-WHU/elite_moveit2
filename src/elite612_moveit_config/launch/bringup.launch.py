from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.substitutions import FindPackageShare
from launch_ros.actions import Node
from launch.substitutions import Command, PathJoinSubstitution
import os


def generate_launch_description():

    pkg_share = FindPackageShare('elite612_moveit_config').find('elite612_moveit_config')
    launch_dir = os.path.join(pkg_share, 'launch')


    robot_description_content = Command(
        ['xacro ', os.path.join(pkg_share, "config", "cs.urdf.xacro")]
    )
    robot_description = {'robot_description': robot_description_content}
    controllers_yaml = os.path.join(pkg_share, "config", "ros2_controllers.yaml")

    # ------------------------------
    # 1) 启动 ros2_control_node
    # ------------------------------
    ros2_control_node = Node(
        package="controller_manager",
        executable="ros2_control_node",
        parameters=[robot_description, controllers_yaml],
        output="both",
    )

    # ------------------------------
    # 2) 启动控制器 spawner
    # ------------------------------
    js_broadcaster_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=[
            "joint_state_broadcaster",
            "--controller-manager-timeout",
            "300",
            "--controller-manager",
            "/controller_manager",
        ],
    )
    arm_controller_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=["arm_controller", "-c", "/controller_manager"],
    )

    # ------------------------------
    # 3) 其他 launch（rsp, MoveGroup, RViz）
    # ------------------------------
    rsp_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(launch_dir, 'rsp.launch.py')
        ),
        launch_arguments={'use_sim_time': 'false'}.items()
    )

    move_group_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(launch_dir, 'move_group.launch.py')
        )
    )

    rviz_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(launch_dir, 'moveit_rviz.launch.py')
        ),
        launch_arguments={'use_sim_time': 'false'}.items()
    )

    return LaunchDescription([
        rsp_launch,
        move_group_launch,
        rviz_launch,
        # ros2_control_node,
        # js_broadcaster_spawner,
        # arm_controller_spawner,
        
    ])
