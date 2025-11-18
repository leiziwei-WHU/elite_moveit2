// gist: programmatic_add_obstacle_and_plan.cpp
#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <moveit/planning_scene_interface/planning_scene_interface.h>
#include <moveit/planning_scene_monitor/planning_scene_monitor.h>
#include <shape_msgs/msg/solid_primitive.hpp>
#include <geometry_msgs/msg/pose.hpp>

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("avoidance_demo_programmatic");
  rclcpp::sleep_for(std::chrono::milliseconds(500));

  static const std::string PLANNING_GROUP = "arm";
  moveit::planning_interface::MoveGroupInterface move_group(node, PLANNING_GROUP);
  moveit::planning_interface::PlanningSceneInterface planning_scene_interface;

  // PlanningSceneMonitor 用于接收 planning scene 消息（可选，但有助于 debug）
  auto tf_buffer = std::make_shared<tf2_ros::Buffer>(node->get_clock());
  auto tf_listener = std::make_shared<tf2_ros::TransformListener>(*tf_buffer);
  planning_scene_monitor::PlanningSceneMonitorPtr psm =
      std::make_shared<planning_scene_monitor::PlanningSceneMonitor>(
          node, "robot_description", tf_buffer, "planning_scene_monitor");
  psm->startSceneMonitor();
  psm->startWorldGeometryMonitor();
  psm->startStateMonitor();

  RCLCPP_INFO(node->get_logger(), "PSM started, adding collision object programmatically...");

  // ======= 第一个方块 =======
    moveit_msgs::msg::CollisionObject box1;
    box1.id = "box1";
    box1.header.frame_id = move_group.getPlanningFrame();

    shape_msgs::msg::SolidPrimitive primitive1;
    primitive1.type = primitive1.BOX;
    primitive1.dimensions = {0.05, 0.05, 0.3};

    geometry_msgs::msg::Pose box1_pose;
    box1_pose.orientation.w = 1.0;
    box1_pose.position.x = 0.5;
    box1_pose.position.y = 0.0;
    box1_pose.position.z = 0.6;

    box1.primitives.push_back(primitive1);
    box1.primitive_poses.push_back(box1_pose);
    box1.operation = box1.ADD;


    // ======= 第二个方块 =======
    moveit_msgs::msg::CollisionObject box2;
    box2.id = "box2";
    box2.header.frame_id = move_group.getPlanningFrame();

    shape_msgs::msg::SolidPrimitive primitive2;
    primitive2.type = primitive2.BOX;
    primitive2.dimensions = {0.05, 0.05, 0.3};

    geometry_msgs::msg::Pose box2_pose;
    box2_pose.orientation.w = 1.0;
    box2_pose.position.x = 0.1;
    box2_pose.position.y = 0;
    box2_pose.position.z = 0.5;

    box2.primitives.push_back(primitive2);
    box2.primitive_poses.push_back(box2_pose);
    box2.operation = box2.ADD;

    planning_scene_interface.applyCollisionObjects({box1, box2});

  RCLCPP_INFO(node->get_logger(), "Added box to planning scene. Waiting for scene to reflect...");

  // 等待 planning scene 更新（简单轮询）
  bool seen = false;
  for (int i = 0; i < 20 && rclcpp::ok(); ++i)
  {
    auto objs = planning_scene_interface.getObjects();
    if (objs.find("box1") != objs.end())
    {
      seen = true;
      break;
    }
    rclcpp::sleep_for(std::chrono::milliseconds(200));
  }
  if (!seen)
    RCLCPP_WARN(node->get_logger(), "PlanningSceneInterface did not report the object yet.");

  
  geometry_msgs::msg::Pose target;
  target.orientation.x = 0.0;
  target.orientation.y = 1.0;
  target.orientation.z = 0.0;
  target.orientation.w = 0.0;
  target.position.x = 0.4;
  target.position.y = 0.3;
  target.position.z = 0.4;
  move_group.setPoseTarget(target);

  moveit::planning_interface::MoveGroupInterface::Plan plan;
  bool ok = (move_group.plan(plan) == moveit::planning_interface::MoveItErrorCode::SUCCESS);
  if (ok)
  {
    RCLCPP_INFO(node->get_logger(), "Plan success, executing...");
    move_group.execute(plan);
  }
  else
  {
    RCLCPP_ERROR(node->get_logger(), "Plan failed!");
  }

  RCLCPP_INFO(node->get_logger(), "Execution done. Node will remain alive so RViz shows scene and trajectory.");
  
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
