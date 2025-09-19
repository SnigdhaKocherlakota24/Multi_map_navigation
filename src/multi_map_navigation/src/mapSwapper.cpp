#include "mapSwapper.h"
#include "logger.h"
#include <cstdlib>
#include <filesystem>

MapSwapper::MapSwapper(const std::string &env_path) : m_envPath_(env_path) {}

bool MapSwapper::SwitchMap(const std::string &map_name) {

  std::filesystem::path map_path = m_envPath_ + "/" + map_name + ".yaml";

  if (std::filesystem::exists(map_path)) {

    std::string ros_cmd =
        "rosrun map_server map_server " + map_path.string() + " &";
    int result = std::system(ros_cmd.c_str());
    if (result) {
      robot_logger::Logger::error("Command not Execute Properly and result {}",
                                  result);
      return false;
    } else {
      robot_logger::Logger::info("Command Executed");
      return true;
    }

  } else {

    robot_logger::Logger::info("File Path not Exist........");
    return false;
  }
}

MapSwapper::~MapSwapper() {}
