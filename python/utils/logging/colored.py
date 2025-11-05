# =============================================================================
# Project: SOLIS_LIB
#
#
#
# Author    Meltwin (github@meltwin.fr)
# Date      05/11/2025 (created 05/11/2025)
# Version   1.0.0
# Copyright Solis Forge | 2025
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
from colorama import Fore, Back, Style
import logging


class ColoredFormatter(logging.Formatter):

    def __init__(
        self, fmt=None, datefmt=None, style="%", validate=True, *, defaults=None
    ):
        super().__init__(fmt, datefmt, style, validate, defaults=defaults)

    FORMATS = {
        logging.DEBUG: Fore.LIGHTBLACK_EX,
        logging.INFO: Fore.WHITE,
        logging.WARNING: Fore.YELLOW,
        logging.ERROR: Back.RED + Style.BRIGHT,
        logging.CRITICAL: Back.MAGENTA + Style.BRIGHT,
    }

    def format(self, record):
        return (
            ColoredFormatter.FORMATS[record.levelno]
            + super().format(record)
            + Style.RESET_ALL
        )
