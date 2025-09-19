#!/usr/bin/env python3
import rospy
from anscer_assignment.msg import AnscerNavigationActionGoal

def send_goal():
    rospy.init_node("transist_office", anonymous=True)

    pub = rospy.Publisher("/ActionNavigation/goal", AnscerNavigationActionGoal, queue_size=10, latch=True)

    goal_msg = AnscerNavigationActionGoal()

    # Fill header
    goal_msg.header.stamp = rospy.Time.now()
    goal_msg.header.frame_id = "map"

    # Fill goal_id (optional, can be left empty)
    goal_msg.goal_id.stamp = rospy.Time.now()
    goal_msg.goal_id.id = "office_goal"

    # Goal pose
    goal_msg.goal.pose.position.x = -2.6
    goal_msg.goal.pose.position.y = 0.89
    goal_msg.goal.pose.position.z = 0.0
    goal_msg.goal.pose.orientation.x = 0.0
    goal_msg.goal.pose.orientation.y = 0.0
    goal_msg.goal.pose.orientation.z = 0.0
    goal_msg.goal.pose.orientation.w = 1.0

    # Target map
    goal_msg.goal.target_map_id = "office_area"

    rospy.loginfo("Publishing goal to office_area...")
    pub.publish(goal_msg)

    rospy.sleep(1)  # small delay to ensure message goes through


if __name__ == "__main__":
    try:
        send_goal()
    except rospy.ROSInterruptException:
        pass
