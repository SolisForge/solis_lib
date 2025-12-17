// ============================================================================
// Project: SOLIS_LIB
//
// Buffered stream reading
//
// Author    Meltwin (github@meltwin.fr)
// Date      13/11/2025 (created 13/11/2025)
// Version   1.0.0
// Copyright Solis Forge | 2025
//           Distributed under MIT License (https://opensource.org/licenses/MIT)
// ============================================================================
#ifndef SOLIS_LIB_BUFFERED_STREAM_HPP
#define SOLIS_LIB_BUFFERED_STREAM_HPP

#include <cstring>
#include <iostream>
#include <istream>

namespace solis {

constexpr int DEFAULT_BUFFER_SIZE{16384};

// ============================================================================
// Stream base
// ============================================================================

template <int _BUFFER_SIZE> struct BufferedStreamBase {

  BufferedStreamBase() = default;
  explicit BufferedStreamBase(char *buffer) : _buffer_ptr(buffer) {}

  ~BufferedStreamBase() {
    close();
    delete_buffer();
  }

  /**
   * @brief Attach a buffer to this buffered input stream
   * @param out_buffer the output buffer to dump the bytes into
   */
  inline void attach(char *out_buffer) { _buffer_ptr = out_buffer; }

  /**
   * @brief Get the internal buffer pointer
   */
  inline char *get_buffer() {
    if (_buffer_ptr == nullptr) {
      _buffer_ptr = new char[_BUFFER_SIZE + 1];
      _own_buffer = true;
    }
    return _buffer_ptr;
  }

  /**
   * @brief Delete the internal buffer if it was initialized by this class, else
   * unlink it.
   */
  void delete_buffer() {
    if (_own_buffer)
      delete _buffer_ptr;
    _own_buffer = false;
    _buffer_ptr = nullptr;
  }

  /**
   * @brief Open the stream to be ready to read or write
   */
  virtual void open() { /* Do nothing by default */ };

  /**
   * @brief Close the stream cleanly
   */
  virtual void close() { /* Do nothing by default */ };

private:
  char *_buffer_ptr = nullptr;
  bool _own_buffer = false;
};

// ============================================================================

/**
 * @brief Interface to read bytes from a source and export it in a buffer
 *
 * @tparam _BUFFER_SIZE the size of the buffer
 */
template <int _BUFFER_SIZE = DEFAULT_BUFFER_SIZE>
struct BufferedInputStreamBase : public BufferedStreamBase<_BUFFER_SIZE> {

  /**
   * @brief Construct a new buffered stream base with a custom buffer
   *
   * @param out_buffer the output buffer to write the bytes in
   */
  explicit BufferedInputStreamBase(char *in_buffer = nullptr)
      : BufferedStreamBase<_BUFFER_SIZE>(in_buffer) {}

  /**
   * @brief Return whether we reached the end of the stream.
   *
   * @return true if we read all stream content
   * @return false otherwise
   */
  virtual bool eos() = 0;

  /**
   * @brief Read N bytes from the input stream and put them in the buffer.
   *
   * @return the number of read bytes
   */
  virtual std::size_t read() = 0;
};

// ============================================================================

/**
 * @brief Interface to process bytes in a buffer.
 *
 * @tparam _BUFFER_SIZE the size of the buffer
 */
template <int _BUFFER_SIZE = DEFAULT_BUFFER_SIZE>
struct BufferedOutputStreamBase : public BufferedStreamBase<_BUFFER_SIZE> {

  /**
   * @brief Construct a new buffered output stream base with a custom buffer
   *
   * @param out_buffer the input buffer to read from
   */
  explicit BufferedOutputStreamBase(char *in_buffer = nullptr)
      : BufferedStreamBase<_BUFFER_SIZE>(in_buffer) {}

  /**
   * @brief Write the bytes in the parser into the stream
   *
   * @param n_bytes the number of bytes to write into the stream (i.e. number of
   * available bytes in the buffer)
   */
  virtual void write(int n_bytes) = 0;
};

// ============================================================================
// Stream implementation for std::istream & std::ostream
// ============================================================================

/**
 * @brief Simple wrapper that read from a stream by blocks and stores the
 * read bytes in a buffer.
 *
 * @tparam _BUFFER_SIZE the size of the buffer
 */
template <int _BUFFER_SIZE = DEFAULT_BUFFER_SIZE>
struct BufferedInputStream : public BufferedInputStreamBase<_BUFFER_SIZE> {

  /**
   * @brief Construct a new Buffered Stream with a custom buffer
   *
   * @param stream the stream to read from
   * @param out_buffer the output buffer to dump the bytes into
   */
  explicit BufferedInputStream(std::istream &stream, char *in_buffer = nullptr)
      : BufferedInputStreamBase<_BUFFER_SIZE>(in_buffer), _stream(stream) {}

  // --------------------------------------------------------------------------
  // Input specific methods
  // --------------------------------------------------------------------------

  bool eos() override { return _stream.eof(); }

  std::size_t read() override {
    _stream.read(this->get_buffer(), _BUFFER_SIZE);
    auto n_read = _stream.gcount();
    if (n_read != _BUFFER_SIZE) {
      this->get_buffer()[n_read] = '\0';
    }
    return n_read;
  };

protected:
  std::istream &_stream;
};

// ============================================================================

/**
 * @brief Simple wrapper that write into a stream by blocks.
 *
 * @tparam _BUFFER_SIZE the size of the buffer
 */
template <int _BUFFER_SIZE = DEFAULT_BUFFER_SIZE>
struct BufferedOutputStream : BufferedOutputStreamBase<_BUFFER_SIZE> {

  /**
   * @brief Construct a new Buffered Stream with a custom buffer
   *
   * @param stream the stream to write to
   * @param out_buffer the input buffer to read from
   */
  explicit BufferedOutputStream(std::ostream &stream,
                                char *out_buffer = nullptr)
      : BufferedOutputStreamBase<_BUFFER_SIZE>(out_buffer), _stream(stream) {}

  // --------------------------------------------------------------------------
  // Output specific methods
  // --------------------------------------------------------------------------

  void write(int n_bytes) override {
    _stream.write(this->get_buffer(), n_bytes);
  }

private:
  std::ostream &_stream;
};

} // namespace solis

#endif