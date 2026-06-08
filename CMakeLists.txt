# =============================================================================
# Project: SOLIS_LIB
# 
# Configuration file for this project
# 
# Author    Meltwin (github@meltwin.fr)
# Date      12/12/2025 (created 04/12/2025)
# Version   1.0.0
# Copyright Solis Forge | 2025 
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
cmake_minimum_required(VERSION 3.25)
project(solis_lib)

find_package(solis_cmake REQUIRED)
set(CMAKE_CXX_STANDARD 17)

solis_namespace(_prjns SET "solis")

# -----------------------------------------------------------------------------
# General utilities shared library
# -----------------------------------------------------------------------------
register_dependency(fmt)
add_solis_library( utils
    DIRECTORIES "utils/src"
    PUBLIC_HEADER "utils/include"
    DEPENDS fmt::fmt
    SHARED
)

# -----------------------------------------------------------------------------
# File IO library
# -----------------------------------------------------------------------------
register_dependency(ZLIB)
add_solis_library( io
    DIRECTORIES "io/src"
    PUBLIC_HEADER "io/include"
    DEPENDS utils ZLIB::ZLIB
    SHARED
)

# -----------------------------------------------------------------------------
# Python modules
# -----------------------------------------------------------------------------
add_solis_python("solis.utils" python/utils)
add_solis_python("solis.resources" python/resources)

add_solis_test(buffered_stream CPP
    FILES tests/test_buffered_stream.cpp
    DEPENDS io
)


solis_install()