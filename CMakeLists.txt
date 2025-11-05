# =============================================================================
# Project: SOLIS_LIB
# 
# Configuration file for this project
# 
# Author    Meltwin (github@meltwin.fr)
# Date      28/10/2025 (created 18/10/2025)
# Version   1.0.0
# Copyright Solis Forge | 2025 
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
cmake_minimum_required(VERSION 3.25)
project(solis_lib)

find_package(solis_cmake REQUIRED)

# add_solis_library(utils
#     DIRECTORY "utils/src"
#     INCLUDES "utils/include"
# )
add_solis_python("solis.utils" python/utils)

solis_install()