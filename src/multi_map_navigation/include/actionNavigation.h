/**
 * @file actionNavigation.h
 * @brief Defines the ActionNavigation class for handling navigation actions.
 * @author Snigdha Kocherlakota
 * @date 2025-09-19
 * @version 1
 */

#pragma once

#include "SQL_lite.h"
#include "actionlib/server/simple_action_server.h"
#include "multi_map_navigation/multiMapNavigationAction.h"
#include "multi_map_navigation/multiMapNavigationActionGoal.h"
#include "multi_map_navigation/multiMapNavigationGoal.h"
#include "geometry_msgs/Pose.h"
#include "mapSwapper.h"
#include "move_base_msgs/MoveBaseAction.h"
#include "ros/node_handle.h"
#include "yamlParser.h"
#include <actionlib/client/simple_action_client.h>
#include <actionlib/server/action_server.h>
#include <memory>
#include <move_base/move_base.h>
#include <ros/ros.h>

/**
 * @file actionNavigation.h
 * @brief Defines the ActionNavigation class for handling navigation actions.
 * @author Your Name
 */

typedef actionlib::SimpleActionServer<multi_map_navigation::multiMapNavigationAction>
    WormHoleServer;

typedef actionlib::SimpleActionClient<move_base_msgs::MoveBaseAction>
    MoveBaseClient;

/**
 * @class ActionNavigation
 * @brief Manages navigation actions, including map swapping and MoveBase
 * integration.
 *
 * This class sets up an action server for navigation, handles map switching,
 * and communicates with MoveBase for robot movement.
 */
class ActionNavigation {

public:
  /**
   * @brief Constructs the ActionNavigation object.
   * @param nh ROS node handle.
   * @param parser Reference to a YamlParser for map configuration.
   */
  ActionNavigation(ros::NodeHandle &nh, YamlParser &parser);

  /**
   * @brief Destructor for ActionNavigation.
   */
  ~ActionNavigation();

  /**
   * @brief Executes the WormHole action server logic.
   */
  void ExecuteWormHoleServer();

  /**
   * @brief Sends a goal to MoveBase for navigation.
   * @param pose Target pose for the robot.
   * @return True if the goal was sent successfully, false otherwise.
   */
  bool MoveBaseAction(const geometry_msgs::Pose &pose);

private:
  /**
   * @brief Converts a vector of floats to a geometry_msgs::Pose.
   * @param path Vector containing [x, y] coordinates.
   * @return geometry_msgs::Pose with the specified position and default
   * orientation.
   */
  geometry_msgs::Pose GetPose(std::vector<float> path) {
    geometry_msgs::Pose pose;
    pose.position.x = path[0];
    pose.position.y = path[1];
    pose.orientation.w = 1.0;
    return pose;
  }

  std::unique_ptr<MapSwapper>
      m_map_swapperPtr_; ///< Pointer to MapSwapper for map switching.
  std::unique_ptr<SQLAmbassador>
      m_sqlite_ptr_; ///< Pointer to SQLAmbassador for database access.
  std::shared_ptr<MoveBaseClient>
      m_action_client_; ///< Shared pointer to MoveBase action client.
  WormHoleServer m_anscer_server_;         ///< Action server for navigation.
  ros::NodeHandle m_nh_;                   ///< ROS node handle.
  std::string m_current_map_{"work_area"}; ///< Name of the current map.

  /**
   * @brief Callback called when MoveBase goal finishes.
   * @param state Final state of the goal.
   * @param result Result of the MoveBase action.
   */
  void doneCb(const actionlib::SimpleClientGoalState &state,
              const move_base_msgs::MoveBaseResultConstPtr &result) {
    if (state == actionlib::SimpleClientGoalState::SUCCEEDED) {
      robot_logger::Logger::info("MoveBase succeeded in doneCb");
    } else if (state == actionlib::SimpleClientGoalState::ABORTED) {
      robot_logger::Logger::info("MoveBase goal aborted in doneCb");
    } else if (state == actionlib::SimpleClientGoalState::PREEMPTED) {
      robot_logger::Logger::info("MoveBase goal preempted in doneCb");
    } else {
      robot_logger::Logger::info("MoveBase failed in doneCb: " +
                                 state.toString());
    }
  }

  /**
   * @brief Callback called when MoveBase goal becomes active.
   */
  void activeCb() { robot_logger::Logger::info("MoveBase goal is now active"); }

  /**
   * @brief Callback called periodically while MoveBase goal is executing.
   * @param feedback Feedback from MoveBase.
   */
  void feedbackCb(const move_base_msgs::MoveBaseFeedbackConstPtr &feedback) {
    robot_logger::Logger::info(
        "Robot at (" + std::to_string(feedback->base_position.pose.position.x) +
        ", " + std::to_string(feedback->base_position.pose.position.y) + ")");
  }
};