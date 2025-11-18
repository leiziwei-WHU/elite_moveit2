# demo.launch.py  
本项目是使用经过修改的moveit2 的 demo.launch.py启动rviz，可以实现rviz中moveit机械臂的规划和执行。  
#  核心是要启动2个内容  
1、joint_trajectory_controller/JointTrajectoryController关节轨迹控制器  
2、FollowJointTrajectory move_group的规划器  

# elite612_avoid_control_sample.cpp  
elite612_avoid_control_sample 实现了向rviz中添加长方体障碍物，调用moveit2接口，给定目标位姿，moveit2自动规划臂章路径并且控制机器人运动的效果。  

# moveit2_tutorials-humble  
moveit2_tutorials-humble 是官方提供的moveit2示例，内部包含丰富的使用示例。  
具体示例如 ： moveit2_tutorials-humble/doc/examples/move_group_interface