// ============================================================================
// Project: SOLIS_LIB
//
//
//
// Author    Meltwin (github@meltwin.fr)
// Date      12/11/2025 (created 12/11/2025)
// Version   1.0.0
// Copyright Solis Forge | 2025
//           Distributed under MIT License (https://opensource.org/licenses/MIT)
// ============================================================================
#ifndef SOLIS_LIB_PATHS_HPP
#define SOLIS_LIB_PATHS_HPP

#include <filesystem>

namespace solis {

/**
 * @brief Get the user home directory
 */
std::filesystem::path home_directory();

/**
 * @brief Get the directory where to store application data
 */
std::filesystem::path app_data_dir();

/**
 * @brief Get the directory where to store application data
 * @param app_name the name of the current application
 */
inline std::filesystem::path app_data_dir(std::string_view &app_name) {
  return app_data_dir().append(app_name);
}

/**
 * @brief Get the directory where to store application configurations
 */
std::filesystem::path app_config_dir();

/**
 * @brief Get the directory where to store application configurations
 * @param app_name the name of the current application
 */
inline std::filesystem::path app_config_dir(std::string_view &app_name) {
  return app_config_dir().append(app_name);
}

} // namespace solis

#endif