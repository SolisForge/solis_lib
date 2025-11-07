# =============================================================================
# Project: SOLIS_LIB
#
# File system utility functions
#
# Author    Meltwin (github@meltwin.fr)
# Date      06/11/2025 (created 06/11/2025)
# Version   1.0.0
# Copyright Solis Forge | 2025
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
from enum import Enum
from platform import system
from pathlib import Path


# =============================================================================
class SystemType(Enum):
    WINDOWS = 0
    LINUX = 1
    MAC_OS = 2

    @staticmethod
    def get_system() -> "SystemType":
        """
        Get the current system through the platform.system function.
        """
        sys_name = system()
        if sys_name.startswith("Win"):
            return SystemType.WINDOWS
        if sys_name.startswith("Lin"):
            return SystemType.LINUX
        if sys_name.startswith("Dar"):
            return SystemType.MAC_OS
        raise ValueError(f"Unsupported system type {sys_name}")


SYSTEM_TYPE = SystemType.get_system()


# =============================================================================
def local_data_dir() -> Path:
    """
    Return the user's app data directory.

    For the several distribution this is localted at:
        - Windows: C:/Users/<username>/AppData/Local
        - Unix-based: /home/<user>/.local/share
    """
    match SYSTEM_TYPE:
        case SystemType.WINDOWS:
            return Path.home().joinpath("AppData", "Local")
        case SystemType.LINUX:
            return Path.home().joinpath(".local", "share")
        case _:
            raise NotImplementedError(
                f"{SYSTEM_TYPE} is unsupported for function {local_data_dir.__name__}"
            )


# =============================================================================
def config_data_dir() -> Path:
    """
    Return the user's app data directory.

    For the several distribution this is localted at:
        - Windows: C:/Users/<username>/AppData/Roaming
        - Unix-based: /home/<user>/.config/
    """
    match SYSTEM_TYPE:
        case SystemType.WINDOWS:
            return Path.home().joinpath("AppData", "Local")
        case SystemType.LINUX:
            return Path.home().joinpath(".config")
        case _:
            raise NotImplementedError(
                f"{SYSTEM_TYPE} is unsupported for function {local_data_dir.__name__}"
            )
