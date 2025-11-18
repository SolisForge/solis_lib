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

#include "solis_lib/io/buffered_stream.hpp"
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

// ============================================================================
int main(int argc, char **argv) { test_buffered_reading(); }