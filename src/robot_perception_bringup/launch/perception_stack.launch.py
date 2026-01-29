from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():

    # --- Camera launch (ASCAMERA) ---
    camera_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(
                get_package_share_directory('ascamera'),
                'launch',
                'hp60c.launch.py'
            )
        )
    )

    # --- CUDA Perception ---
    perception_node = Node(
        package='perception_cuda',
        executable='perception_node',
        name='perception_cuda_node',
        output='screen'
    )

    # --- FSM ---
    fsm_node = Node(
        package='fsm_node',
        executable='fsm_node',
        name='fsm_node',
        output='screen'
    )

    return LaunchDescription([
        camera_launch,
        perception_node,
        fsm_node
    ])

