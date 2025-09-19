#include "actionNavigation.h"
#include "SQL_lite.h"
#include "actionlib/client/simple_client_goal_state.h"
#include "actionlib_msgs/GoalStatus.h"
#include "multi_map_navigation/multiMapNavigationActionResult.h"
#include "geometry_msgs/Pose.h"
#include "logger.h"
#include "mapSwapper.h"
#include "move_base_msgs/MoveBaseGoal.h"
#include "ros/duration.h"
#include "ros/node_handle.h"
#include "yamlParser.h"
#include <memory>
#include <vector>

ActionNavigation::ActionNavigation(ros::NodeHandle &nh, YamlParser &parser)
    : m_nh_(nh), m_anscer_server_(m_nh_, "ActionNavigation", false) {
  m_map_swapperPtr_ = std::make_unique<MapSwapper>(parser.getMapPath());
  m_sqlite_ptr_ = std::make_unique<SQLAmbassador>(parser.getDBPath());
  m_action_client_ =
      std::make_shared<MoveBaseClient>(m_nh_, "move_base", false);
  m_anscer_server_.registerGoalCallback(
      std::bind(&ActionNavigation::ExecuteWormHoleServer, this));
  m_anscer_server_.start();
}

void ActionNavigation::ExecuteWormHoleServer() {
  auto goal = m_anscer_server_.acceptNewGoal();
  robot_logger::Logger::info("Goal X = {} Y={} Map={}", goal->pose.position.x,
                             goal->pose.position.y, goal->target_map_id);

  multi_map_navigation::multiMapNavigationActionResult result;
  std::vector<std::string> store_maps;

  // Build path sequence
  robot_logger::Logger::info("Current Map {}", m_current_map_.c_str());
  if (m_current_map_ != goal->target_map_id) {
    if ((m_current_map_ == "office_area" &&
         goal->target_map_id == "coffee_area") ||
        (m_current_map_ == "coffee_area" &&
         goal->target_map_id == "office_area")) {
      store_maps = {m_current_map_, "work_area", goal->target_map_id};
    } else {
      store_maps = {m_current_map_, goal->target_map_id};
    }
  } else {
    store_maps = {goal->target_map_id};
  }

  robot_logger::Logger::info("maps = {}", store_maps.size());
  // Traverse path
  for (size_t i = 0; i < store_maps.size(); ++i) {
    // Preemption check
    if (m_anscer_server_.isPreemptRequested()) {
      result.result.success = false;
      m_anscer_server_.setPreempted(result.result, "Goal preempted");
      return;
    }

    if (i == store_maps.size() - 1) {
      // Final destination

      if (!MoveBaseAction(goal->pose)) {
        result.result.success = false;
        m_anscer_server_.setAborted(result.result, "Final move failed");
        break;
      }
    } else {
      // Intermediate overlap
      robot_logger::Logger::info("Current Map {} Next Map {}", store_maps[i],
                                 store_maps[i + 1]);

      auto pose =
          m_sqlite_ptr_->getOverLapCordinate(store_maps[i], store_maps[i + 1]);
      if (pose.empty()) {
        robot_logger::Logger::error("Path was not retrieved properly.......");
        result.result.success = false;
        m_anscer_server_.setAborted(result.result);
        return;
      }

      for (auto p : pose) {
        robot_logger::Logger::error("Pose {}", p);
      }

      auto overlapPose = GetPose(pose);
      if (!MoveBaseAction(overlapPose)) {
        result.result.success = false;
        m_anscer_server_.setAborted(result.result, "Overlap move failed");
        return;
      }

      // Switch to next map
      m_map_swapperPtr_->SwitchMap(store_maps[i + 1]);
      m_current_map_ = store_maps[i + 1];
      std::this_thread::sleep_for(std::chrono::seconds(2)); // Sleep 1 second
    }
  }

  result.result.success = true;
  m_anscer_server_.setSucceeded(result.result, "All goals completed");
  robot_logger::Logger::warn("All Goal Completed....");
}

bool ActionNavigation::MoveBaseAction(const geometry_msgs::Pose &Pose) {
  // Wait for move_base server
  if (!m_action_client_->waitForServer(ros::Duration(2.0))) {
    robot_logger::Logger::info("MoveBase server is not online");
    return false;
  }

  // Prepare goal
  move_base_msgs::MoveBaseGoal goal;
  goal.target_pose.header.frame_id = "map"; // Use your global frame
  goal.target_pose.header.stamp = ros::Time::now();
  goal.target_pose.pose = Pose;

  // Send goal with callbacks
  m_action_client_->sendGoal(
      goal, boost::bind(&ActionNavigation::doneCb, this, _1, _2),
      boost::bind(&ActionNavigation::activeCb, this),
      boost::bind(&ActionNavigation::feedbackCb, this, _1));

  robot_logger::Logger::info("MoveBase goal sent. Waiting for result...");

  // Polling loop for indefinite wait while processing callbacks
  ros::Rate rate(20); // 20 Hz
  while (ros::ok() && !m_action_client_->getState().isDone()) {
    ros::spinOnce(); // Process callbacks
    rate.sleep();
  }

  // Check final state
  actionlib::SimpleClientGoalState state = m_action_client_->getState();
  if (state == actionlib::SimpleClientGoalState::SUCCEEDED) {
    robot_logger::Logger::info("MoveBase succeeded");
    return true;
  } else {
    robot_logger::Logger::info("MoveBase failed: " + state.toString());
    return false;
  }
}

ActionNavigation::~ActionNavigation() {}