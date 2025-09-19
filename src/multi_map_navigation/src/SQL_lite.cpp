#include "SQL_lite.h"
#include "logger.h"

SQLAmbassador::SQLAmbassador(const std::string &path) {
  if (sqlite3_open(path.c_str(), &m_sqlite_)) {
    robot_logger::Logger::error("Failed to Open the Path");
    m_sqlite_ = nullptr;
  }
}

std::vector<float> SQLAmbassador::getOverLapCordinate(std::string &current_map,
                                                      std::string &target_map) {

  std::vector<float> pose;
  pose.clear();

  float x, y, yaw;
  std::string sql =
      "SELECT from_x, from_y FROM wormholes WHERE from_map = ? AND to_map = ?;";
  sqlite3_stmt *stmt;

  robot_logger::Logger::info("Executing query: %s", sql.c_str());

  if (sqlite3_prepare_v2(m_sqlite_, sql.c_str(), -1, &stmt, nullptr) ==
      SQLITE_OK) {
    sqlite3_bind_text(stmt, 1, current_map.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, target_map.c_str(), -1, SQLITE_TRANSIENT);

    int step_result = sqlite3_step(stmt);
    if (step_result == SQLITE_ROW) {

      x = sqlite3_column_double(stmt, 0);
      y = sqlite3_column_double(stmt, 1);
      pose.clear();
      pose.resize(3);
      pose = {x, y, yaw};

    } else {
      robot_logger::Logger::info(
          "No wormhole found from %s to %s. Step result: %d",
          current_map.c_str(), target_map.c_str(), step_result);
      pose.clear();
    }
    sqlite3_finalize(stmt);
  } else {
    robot_logger::Logger::error("Query failed: %s", sqlite3_errmsg(m_sqlite_));
  }

  return pose;
}

SQLAmbassador::~SQLAmbassador() {}