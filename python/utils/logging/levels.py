# =============================================================================
# Project: SOLIS_LIB
#
# Log level enumeration
#
# Author    Meltwin (github@meltwin.fr)
# Date      08/11/2025 (created 08/11/2025)
# Version   1.0.0
# Copyright Solis Forge | 2025
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
from enum import IntEnum
import logging


# =============================================================================
class LogLevel(IntEnum):
    """
    Enumeration for python log levels
    """

    NOTSET = logging.NOTSET
    DEBUG = logging.DEBUG
    INFO = logging.INFO
    WARNING = logging.WARNING
    ERROR = logging.ERROR
    FATAL = logging.FATAL

    # -------------------------------------------------------------------------
    @staticmethod
    def from_string(name: str) -> "LogLevel":
        for level_name, level in LogLevel.__members__.items():
            if level_name == name:
                return level
        raise ValueError(f"No logging level {level_name} exist!")
