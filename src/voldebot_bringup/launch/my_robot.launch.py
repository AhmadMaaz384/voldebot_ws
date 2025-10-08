from launch import LaunchDescription
from launch_ros.actions import Node
from launch.substitutions import Command, FindExecutable, PathJoinSubstitution
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():
    # Path to your URDF Xacro
    description_pkg = get_package_share_directory('voldebot_description')
    urdf_file = os.path.join(description_pkg, 'urdf', 'my_robot.urdf.xacro')

    # Path to controllers YAML
    controller_pkg = get_package_share_directory('voldebot_controller')
    controllers_yaml = os.path.join(controller_pkg, 'hardware', 'config', 'voldebot_controllers.yaml')

    # Generate robot_description from xacro
    robot_description = Command([
        PathJoinSubstitution([FindExecutable(name='xacro')]),
        ' ',
        urdf_file
    ])

    # Node: robot_state_publisher
    robot_state_publisher_node = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        parameters=[{'robot_description': robot_description}]
    )

    # Node: ros2_control_node (controller_manager)
    control_node = Node(
        package='controller_manager',
        executable='ros2_control_node',
        parameters=[{'robot_description': robot_description,
                     'use_sim_time': False},
                    controllers_yaml],
        output='screen'
    )

    return LaunchDescription([
        robot_state_publisher_node,
        control_node
    ])

