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
#include "solis_lib/io/paths.hpp"
#include <cstdlib>
#include <filesystem>
#include <string_view>

namespace solis {

std::filesystem::path home_directory() {
#if WIN32
  return std::filesystem::path(std::getenv("USER"));
#else
  return std::filesystem::path(std::getenv("$HOME"));
#endif
}

std::filesystem::path app_data_dir() {
  auto root = home_directory();
#if WIN32
  return root.append("AppData").append("Local");
#else
  return root.append(".local").append("share");
#endif
}

std::filesystem::path app_config_dir() {
  auto root = home_directory();
#if WIN32
  return root.append("AppData").append("Roaming");
#else
  return root.append(".config");
#endif
}

} // namespace solis