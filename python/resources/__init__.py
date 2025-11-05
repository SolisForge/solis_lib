# =============================================================================
# Project: SOLIS_LIB
#
# General resources for solis applications
#
# Author    Meltwin (github@meltwin.fr)
# Date      05/11/2025 (created 05/11/2025)
# Version   1.0.0
# Copyright Solis Forge | 2025
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
from pathlib import Path

RESOURCE_ROOT = Path(__file__).parent
LOGGER_CONF = RESOURCE_ROOT.joinpath("logging.conf")
