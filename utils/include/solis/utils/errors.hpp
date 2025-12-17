// ============================================================================
// Project: SOLIS_LIB
//
// Common errors defiition
//
// Author    Meltwin (github@meltwin.fr)
// Date      13/11/2025 (created 13/11/2025)
// Version   1.0.0
// Copyright Solis Forge | 2025
//           Distributed under MIT License (https://opensource.org/licenses/MIT)
// ============================================================================
#ifndef SOLIS_LIB_ERRORS_COMMON_HPP
#define SOLIS_LIB_ERRORS_COMMON_HPP

#include "solis/utils/types.hpp"
#include <exception>
#include <fmt/format.h>
#include <string>

namespace solis {

// ============================================================================

/**
 * @brief Base error for the solis stack.
 * It takes a string as input to allow for fmt::format usage.
 */
struct SolisError : std::exception {
  explicit SolisError(const std::string &in) : error_msg(in) {}
  explicit SolisError(const char *in) : error_msg(std::string(in)) {}
  const char *what() const noexcept override { return error_msg.c_str(); }

protected:
  const std::string error_msg;
};

// ============================================================================

/**
 * @brief Error to be raised if a file has not been found.
 */
struct FileNotFoundError : SolisError {
  sconstchar MSG_FORMAT{"Unknown file \"{:s}\"!"};
  explicit FileNotFoundError(const char *filename)
      : SolisError(fmt::format(MSG_FORMAT, filename)) {}
};

// ============================================================================

/**
 * @brief File IO error.
 * This error is to be raised by problem arise from fopen, fread, ...
 * It automatically process the errno code to make it human readable.
 */
struct FileIOError : SolisError {
  sconstchar MSG_FORMAT{"File IO failed with code {:d} ({:s})!"};
  FileIOError()
      : SolisError(fmt::format(MSG_FORMAT, errno, code2char(errno))) {}

  /**
   * @brief Convert an errno error code into a user readable string.
   *
   * @param err the errno integer error
   * @return a human-understandable error string
   */
  static constexpr const char *code2char(int err) {
    switch (err) {
    case EACCES:
      return "EACCES: Permission denied!";
    case EINTR:
      return "EINTR: Interupt caught during open!";
    case EISDIR:
      return "EISDIR: Given path is a directory!";
    case ELOOP:
      return "ELOOP: Too many symbolic link has been followed!";
    case EMFILE:
      return "EMFILE: Too many files are opened in this process!";
    case ENAMETOOLONG:
      return "ENAMETOOLONG: The path name is too long!";
    case ENFILE:
      return "ENFILE: Too many files are opened in the system!";
    case ENOENT:
      return "ENOENT: The given path does not correspond to any existing file!";
    case ENOSPC:
      return "ENOSPC: The directory can't be expanded!";
    case ENOTDIR:
      return "ENOTDIR: A component of the path is not a directory!";
    case ENXIO:
      return "ENXIO: Filename is a special character!";
    case EOVERFLOW:
      return "EOVERFLOW: The size of the file is too big for the type off_t!";
    case EROFS:
      return "EROFS: The file is in a read-only file system and the mode "
             "requires "
             "write-access!";
    case EINVAL:
      return "EINVAL: The mode is invalid!";
    case ENOMEM:
      return "ENOMEM: Not enough storage space available!";
    case ETXTBSY:
      return "ETXTBSY: The file is a pure procedure and mode requires write "
             "access!";
    default:
      return "UNKNOWN";
    }
  }
};

} // namespace solis

#endif