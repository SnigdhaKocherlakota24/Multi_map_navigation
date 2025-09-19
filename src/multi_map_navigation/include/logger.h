/**
 * @file logger.h
 * @brief Logger utility for colored console output using spdlog.
 * @author Snigdha Kocherlakota
 * @date 2025-09-19
 * @version 1
 */

#pragma once

#include <iostream>
#include <memory>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

using string_view_t = fmt::basic_string_view<char>;

namespace robot_logger {

/**
 * @class Logger
 * @brief Provides static logging methods for info, warning, and error messages.
 *
 * This class wraps spdlog for colored console logging and ensures the logger
 * is initialized before use.
 */
class Logger {
public:
  /**
   * @brief Initializes the logger if not already initialized.
   */
  static void init() {
    if (!m_console_logger_) {
      m_console_logger_ = spdlog::stderr_color_mt("console");
      spdlog::flush_on(spdlog::level::info);
    }
  }

  /**
   * @brief Logs an info-level message.
   * @tparam Args Variadic template arguments for formatting.
   * @param string The format string.
   * @param args Arguments to format into the string.
   */
  template <typename... Args>
  static void info(string_view_t string, const Args &... args) {
    init();
    m_console_logger_->info(string, args...);
  }

  /**
   * @brief Logs a warning-level message.
   * @tparam Args Variadic template arguments for formatting.
   * @param string The format string.
   * @param args Arguments to format into the string.
   */
  template <typename... Args>
  static void warn(string_view_t string, const Args &... args) {
    init();
    m_console_logger_->warn(string, args...);
  }

  /**
   * @brief Logs an error-level message.
   * @tparam Args Variadic template arguments for formatting.
   * @param string The format string.
   * @param args Arguments to format into the string.
   */
  template <typename... Args>
  static void error(string_view_t string, const Args &... args) {
    init();
    m_console_logger_->error(string, args...);
  }

private:
  Logger() = default;
  ~Logger() = default;

  inline static std::shared_ptr<spdlog::logger> m_console_logger_{
      nullptr}; ///< Shared pointer to the spdlog logger instance.
};

} // namespace robot_logger
