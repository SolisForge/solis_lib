# =============================================================================
# Project: SOLIS_LIB
#
# Type utilitary classes and functions related to Enum.
#
# Author    Meltwin (github@meltwin.fr)
# Date      28/10/2025 (created 28/10/2025)
# Version   1.0.0
# Copyright Solis Forge | 2025
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
from enum import Enum
from typing import TypeVar

_T = TypeVar("_T", bound=Enum)


# =============================================================================
def str_to_enum(cls: type[_T], value: str) -> _T:
    """
    Get the enumeration from the string value
    """
    print(cls)
    print(cls.__members__.items())
    for name, v in cls.__members__.items():
        if name.lower() == value:
            return v
    raise ValueError(f'string "{value}" cannot be converted to {cls.__name__}')
