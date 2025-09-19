/**
 * @file mapSwapper.h
 * @brief Declaration of the MapSwapper class for switching ROS maps.
 * @author Snigdha Kocherlakota
 * @date 2025-09-19
 * @version 1
 */

#pragma once

#include "logger.h"
#include <filesystem>

/**
 * @class MapSwapper
 * @brief Handles switching between different map files in a ROS environment.
 *
 * This class provides functionality to switch the active map by launching
 * the map_server with a specified map file.
 */
class MapSwapper {

public:
  /**
   * @brief Constructs a MapSwapper object with the given environment path.
   * @param env_path Path to the directory containing map files.
   */
  MapSwapper(const std::string &env_path);

  /**
   * @brief Switches the active map by launching the map_server with the
   * specified map.
   * @param map_name Name of the map (without extension) to switch to.
   * @return True if the map was switched successfully, false otherwise.
   */
  bool SwitchMap(const std::string &map_name);

  /**
   * @brief Destructor for MapSwapper.
   */
  ~MapSwapper() ;

private:
  std::string m_envPath_; ///< Path to the directory containing map files.
};
