// ============================================================================
// Project: SOLIS_LIB
//
// Test to ensure the well-behaving of buffered streams
//
// Author    Meltwin (github@meltwin.fr)
// Date      18/11/2025 (created 18/11/2025)
// Version   1.0.0
// Copyright Solis Forge | 2025
//           Distributed under MIT License (https://opensource.org/licenses/MIT)
// ============================================================================

#include "solis/io/buffered_stream.hpp"
#include <cstring>
#include <iostream>
#include <sstream>

// ============================================================================

void test_buffered_reading() {
  std::stringstream ss;
  ss << "123412341234";

  int iter = 0;
  auto input = solis::BufferedInputStream<4>(ss);
  while (!input.eos() && iter < 5) {
    auto N = input.read();

    if (N == 0)
      break;

    // Check values
    if (N != 4)
      std::cerr << "[i = " << iter << "] Invalid number of bytes read = " << N
                << " != 4" << std::endl;
    if (std::strcmp("1234", input.get_buffer()) != 0)
      std::cerr << "[i = " << iter
                << "] Different buffer content = " << input.get_buffer()
                << std::endl;

    iter++;
  }
}

void test_buffered_writing() {
  std::stringstream ss;
  auto output = solis::BufferedOutputStream<4>(ss);

  auto buffer = output.get_buffer();
  for (size_t i = 0; i < 3; i++) {
    buffer[0] = '1' + static_cast<char>(4 * i);
    buffer[1] = '2' + static_cast<char>(4 * i);
    buffer[2] = '3' + static_cast<char>(4 * i);
    buffer[3] = '4' + static_cast<char>(4 * i);

    output.write(4);
  }
  std::cout << "Output: \"" << ss.str() << "\" with size " << ss.str().length()
            << std::endl;
}

// ============================================================================
int main(int argc, char **argv) {
  test_buffered_reading();
  test_buffered_writing();
}