#include "actionNavigation.h"
#include "logger.h"
#include "ros/init.h"
#include "ros/node_handle.h"
#include "yamlParser.h"
#include <memory>

int main(int argc, char **argv) {

  ros::init(argc, argv, "MultiMapNavigation");

  ros::NodeHandle nh;

  YamlParser path_parser_{
      "/home/snigdha/multi_map_navigation/src/multi_map_navigation/config/pathConfig.yaml"};

  robot_logger::Logger::error("Working.......");

  std::unique_ptr<ActionNavigation> nav_start =
      std::make_unique<ActionNavigation>(nh, path_parser_);

  ros::spin();

  ros::shutdown();

  return 0;
}