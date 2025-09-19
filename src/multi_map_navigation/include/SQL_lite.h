/**
 * @file SQL_lite.h
 * @brief Handles SQLite database operations for map overlap queries.
 * @author Snigdha Kocherlakota
 * @date 2025-09-19
 * @version 1
 */

#pragma once

#include "logger.h"
#include <memory>
#include <sqlite3.h>
#include <string>
#include <vector>

/**
 * @class SQLAmbassador
 * @brief Provides methods to interact with the SQLite database for map overlap
 * queries.
 *
 * This class manages the connection to the SQLite database and provides
 * functionality to retrieve overlap coordinates between maps.
 */
class SQLAmbassador {

public:
  /**
   * @brief Constructs the SQLAmbassador and opens the SQLite database.
   * @param path Path to the SQLite database file.
   */
  SQLAmbassador(const std::string &path);

  /**
   * @brief Destructor. Closes the SQLite database connection.
   */
  ~SQLAmbassador();

  /**
   * @brief Retrieves overlap coordinates between two maps from the database.
   * @param current_map Name of the current map.
   * @param target_map Name of the target map.
   * @return Vector of floats representing the overlap coordinates.
   */
  std::vector<float> getOverLapCordinate(std::string &current_map,
                                         std::string &target_map);

private:
  sqlite3 *m_sqlite_; ///< Pointer to the SQLite database connection.
};