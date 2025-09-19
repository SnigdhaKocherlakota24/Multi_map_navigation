/**
 * @file yamlParser.h
 * @brief YAML configuration parser for extracting map and database paths.
 * @author Snigdha Kocherlakota
 * @date 2025-09-19
 * @version 1
 */

#pragma once

#include <iostream>
#include <string>
#include <yaml-cpp/yaml.h>

/**
 * @class YamlParser
 * @brief Parses a YAML configuration file to extract map and database paths.
 *
 * This class loads a YAML file and provides access to the map and database
 * paths defined under the "PathConfig" section.
 */
class YamlParser {
public:
  /**
   * @brief Constructs a YamlParser and loads the configuration from the given
   * file path.
   * @param path Path to the YAML configuration file.
   */
  explicit YamlParser(const std::string &path) {
    try {
      m_config_ = YAML::LoadFile(path);
      setDecoding();
    } catch (const YAML::BadFile &e) {
      std::cerr << "Error: Unable to load config file [" << path << "]. "
                << e.what() << std::endl;
    } catch (const std::exception &e) {
      std::cerr << "Unexpected error while loading YAML: " << e.what()
                << std::endl;
    }
  }

  /**
   * @brief Destructor for YamlParser.
   */
  ~YamlParser() = default;

  /**
   * @brief Gets the database path from the configuration.
   * @return The database path as a string.
   */
  std::string getDBPath() const { return m_db_path_; }

  /**
   * @brief Gets the map path from the configuration.
   * @return The map path as a string.
   */
  std::string getMapPath() const { return m_map_path_; }

private:
  /**
   * @brief Decodes the YAML configuration to extract map and database paths.
   */
  void setDecoding() {
    try {
      if (!m_config_ || !m_config_["PathConfig"]) {
        std::cerr << "Error: Missing 'PathConfig' in YAML file." << std::endl;
        return;
      }

      YAML::Node pathConfig = m_config_["PathConfig"];

      if (pathConfig["map_path"] && pathConfig["map_path"].IsScalar()) {
        m_map_path_ = pathConfig["map_path"].as<std::string>();
      } else {
        m_map_path_.clear();
        std::cerr << "Warning: 'map_path' not found or invalid." << std::endl;
      }

      if (pathConfig["db_path"] && pathConfig["db_path"].IsScalar()) {
        m_db_path_ = pathConfig["db_path"].as<std::string>();
      } else {
        m_db_path_.clear();
        std::cerr << "Warning: 'db_path' not found or invalid." << std::endl;
      }

      std::cout << "YAML loaded safely:\n"
                << "  Map path = [" << m_map_path_ << "]\n"
                << "  DB path  = [" << m_db_path_ << "]\n";

    } catch (const YAML::Exception &e) {
      std::cerr << "YAML parsing error: " << e.what() << std::endl;
    } catch (const std::exception &e) {
      std::cerr << "std::exception while parsing: " << e.what() << std::endl;
    }
  }

  YAML::Node m_config_;    ///< YAML configuration node.
  std::string m_db_path_;  ///< Database path extracted from YAML.
  std::string m_map_path_; ///< Map path extracted

};
