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
#include "solis_lib/io/zlib.hpp"
#include "solis_lib/utils/errors.hpp"

namespace solis {

// ============================================================================

/**
 * @brief Construct a new z_stream object
 */
z_stream new_zstream() {
  z_stream strm;
  strm.zalloc = Z_NULL;
  strm.zfree = Z_NULL;
  strm.opaque = Z_NULL;
  strm.avail_in = 0;
  strm.next_in = Z_NULL;
  return strm;
}

// ============================================================================

template <int _INPUT_SIZE, int _OUTPUT_SIZE>
void ZLibProcessor::uncompress(BufferedInputStreamBase<_INPUT_SIZE> &s1,
                               BufferedOutputStreamBase<_OUTPUT_SIZE> &s2,
                               CompressionAlgo format) {
  z_stream strm = new_zstream();
  try {
    // Open and initialize streams
    int ret = inflateInit2(&strm, format);
    // int ret = inflateInit(&strm);
    if (ret != Z_OK)
      throw ZLibError(ret, strm.msg);
    s1.open();
    s2.open();

    s1.attach(strm.next_in);
    s2.attach(strm.next_out);
    do {
      // Read data by chunks
      strm.avail_in = s1.read();
      if (strm.avail_in == 0)
        break;
      strm.next_in = s1.get_buffer();

      // Run inflate on input buffer
      do {
        strm.avail_out = _OUTPUT_SIZE;
        strm.next_out = s2.get_buffer();
        ret = inflate(&strm, Z_NO_FLUSH);

        switch (ret) {
        case Z_NEED_DICT:
        case Z_DATA_ERROR:
        case Z_MEM_ERROR:
          throw ZLibError(ret, strm.msg);
        }

        // Write uncompressed bytes to output stream
        unsigned int have = _OUTPUT_SIZE - strm.avail_out;
        s2.write(have);
      } while (strm.avail_out == 0);
    } while (ret != Z_STREAM_END);

    // Close handles
    (void)inflateEnd(&strm);
    s1.close();
    s2.close();
  } catch (const FileIOError e) {
    (void)inflateEnd(&strm);
    s1.close();
    s2.close();
    throw e;
  } catch (const ZLibError e) {
    (void)inflateEnd(&strm);
    s1.close();
    s2.close();
    throw e;
  }
}

// ============================================================================

template <int _INPUT_SIZE, int _OUTPUT_SIZE>
void ZLibProcessor::compress(BufferedInputStreamBase<_INPUT_SIZE> &s1,
                             BufferedOutputStreamBase<_OUTPUT_SIZE> &s2,
                             unsigned char level, CompressionAlgo format) {

  z_stream strm = new_zstream();
  try {
    // Open and initialize streams
    int ret = deflateInit2(&strm, level, Z_DEFLATED, format, MAX_MEM_LEVEL,
                           Z_DEFAULT_STRATEGY);
    if (ret != Z_OK)
      throw ZLibError(ret, strm.msg);
    s1.open();
    s2.open();

    int flush;
    do {
      // Read data by chunks
      strm.avail_in = s1.read();
      if (strm.avail_in == 0)
        break;
      strm.next_in = s1.get_buffer();

      flush = s1->eos() ? Z_FINISH : Z_NO_FLUSH;

      // Run inflate on input buffer
      do {
        strm.avail_out = _OUTPUT_SIZE;
        strm.next_out = s2.get_buffer();
        ret = deflate(&strm, flush);
        switch (ret) {
        case Z_NEED_DICT:
        case Z_DATA_ERROR:
        case Z_MEM_ERROR:
          throw ZLibError(ret, strm.msg);
        }

        // Write uncompressed bytes to output stream
        unsigned int have = _OUTPUT_SIZE - strm.avail_out;
        s2.write(have);
      } while (strm.avail_out == 0);
    } while (flush != Z_FINISH);

    (void)deflateEnd(&strm);
    s1.close();
    s2.close();
  } catch (const FileIOError e) {
    (void)deflateEnd(&strm);
    s1.close();
    s2.close();
    throw e;
  } catch (const ZLibError e) {
    (void)deflateEnd(&strm);
    s1.close();
    s2.close();
    throw e;
  }
}

} // namespace solis