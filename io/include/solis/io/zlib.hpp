// ============================================================================
// Project: SOLIS_LIB
//
// ZLib integration to read compressed files
//
// Author    Meltwin (github@meltwin.fr)
// Date      13/11/2025 (created 13/11/2025)
// Version   1.0.0
// Copyright Solis Forge | 2025
//           Distributed under MIT License (https://opensource.org/licenses/MIT)
// ============================================================================
#ifndef SOLIS_LIB_ZLIB_HPP
#define SOLIS_LIB_ZLIB_HPP

// ZLib custom definitions
// ============================================================================
#include <cstdint>
#if defined(_WIN32) && !defined(_CRT_NONSTDC_NO_DEPRECATE)
#define _CRT_NONSTDC_NO_DEPRECATE
#endif
#include <zlib.h>
#if defined(MSDOS) || defined(OS2) || defined(WIN32) || defined(__CYGWIN__)
#include <fcntl.h>
#include <io.h>
#define SET_BINARY_MODE(file) setmode(fileno(file), O_BINARY)
#else
#define SET_BINARY_MODE(file)
#endif

// Solis imports
// ============================================================================
#include "solis/io/buffered_stream.hpp"
#include "solis/utils/errors.hpp"

namespace solis {

// ============================================================================

/**
 * @brief ZLIB processing error.
 * This error is to be raised when an error arise with the zlib methods.
 * It takes care of exporting the error integer code in a human readable
 * message.
 */
struct ZLibError : SolisError {
  sconstchar MSG_FORMAT{"ZLib failed with code {:d} ({:s}: {:s})!"};
  ZLibError(int err_code, const char *msg)
      : SolisError(
            fmt::format(MSG_FORMAT, err_code, code2char(err_code), msg)) {}

  /**
   * @brief Convert the ZLIB error code into a string.
   *
   * @param code the ZLIB error code
   * @return a corresponding human-readable string
   */
  static constexpr const char *code2char(int code) {
    switch (code) {
    case Z_OK:
      return "OK";
    case Z_STREAM_END:
      return "STREAM_END";
    case Z_NEED_DICT:
      return "NEED_DICT";
    case Z_ERRNO:
      return "ERRNO";
    case Z_STREAM_ERROR:
      return "STEAM_ERROR";
    case Z_DATA_ERROR:
      return "DATA_ERROR";
    case Z_MEM_ERROR:
      return "MEM_ERROR";
    case Z_BUF_ERROR:
      return "BUF_ERROR";
    case Z_VERSION_ERROR:
      return "VERSION_ERROR";
    default:
      return "UNKNOWN";
    }
  }
};

// ============================================================================

/**
 * @brief Compression algorithm supported by Zlib
 *
 */
enum class CompressionAlgo : int8_t {
  ALGO_ZLIB = MAX_WBITS,
  ALGO_DEFLATE = -MAX_WBITS,
  ALGO_GZIP = MAX_WBITS | 16
};

/**
 * @brief Functions to read from and write in compressed files with the Zlib
 * library.
 */
struct ZLibProcessor {

  /**
   * @brief Read from a compressed stream and export it in the output buffer
   *
   * @param s1 the stream to read from
   * @param s2 the stream to write into
   * @param format which algorithm to use to inflate the stream
   */
  template <int _INPUT_SIZE, int _OUTPUT_SIZE>
  static void uncompress(BufferedInputStreamBase<_INPUT_SIZE> &s1,
                         BufferedOutputStreamBase<_OUTPUT_SIZE> &s2,
                         CompressionAlgo format = CompressionAlgo::ALGO_GZIP);

  /**
   * @brief Read from a uncompressed stream and export its compressed equivalent
   * in the output buffer
   *
   * @param s1 the stream to read from
   * @param s2 the stream to write into
   * @param level the compression level to use
   * @param format which algorithm to use to deflate the stream
   */
  template <int _INPUT_SIZE, int _OUTPUT_SIZE>
  static void compress(BufferedInputStreamBase<_INPUT_SIZE> &s1,
                       BufferedOutputStreamBase<_OUTPUT_SIZE> &s2,
                       unsigned char level = 6,
                       CompressionAlgo format = CompressionAlgo::ALGO_GZIP);
};

} // namespace solis

#endif