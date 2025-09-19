cmake_minimum_required(VERSION 3.0.2)
project(multi_map_navigation)


#####################################
## Compiler and Language Standard  ##
#####################################

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#####################################
## Find Dependencies and Packages  ##
#####################################

find_package(catkin REQUIRED COMPONENTS
  actionlib
  actionlib_msgs
  geometry_msgs
  message_generation
  message_runtime
  roscpp
  rospy
  std_msgs
)

find_package(SQLite3 REQUIRED)
find_package(yaml-cpp REQUIRED)

##############################
## Action and Message Files ##
##############################

add_action_files(
  FILES
  multiMapNavigation.action
)

generate_messages(
  DEPENDENCIES
  actionlib_msgs   geometry_msgs   std_msgs
)


###################################
## catkin specific configuration ##
###################################

catkin_package(
 INCLUDE_DIRS include
 CATKIN_DEPENDS actionlib actionlib_msgs geometry_msgs message_generation message_runtime roscpp rospy std_msgs
)

###########
## Build ##
###########

include_directories(
  include
  ${catkin_INCLUDE_DIRS}
  ${SQLite3_INCLUDE_DIRS}
)

#############################
## Executable and Linking  ##
#############################

add_executable(${PROJECT_NAME} 
                src/main.cpp 
                src/actionNavigation.cpp 
                src/mapSwapper.cpp
                src/SQL_lite.cpp)

add_dependencies(${PROJECT_NAME} ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})

target_link_libraries(${PROJECT_NAME} ${catkin_LIBRARIES} sqlite3 yaml-cpp)
