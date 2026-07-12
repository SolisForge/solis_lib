# =============================================================================
# Project: SOLIS_LIB
#
#
#
# Author    Meltwin (github@meltwin.fr)
# Date      12/07/2026 (created 12/07/2026)
# Version   1.0.0
# Copyright Solis Forge | 2026
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
from logging import Logger
from traceback import format_tb


# =============================================================================
def pretty_error(
    logger: Logger, error: BaseException, with_traceback: bool = True
) -> None:
    """
    Print error as a pretty string

    Parameters
    ----------
    logger: Logger
        Logger to use to log the prettified error
    error: BaseException
        The error to log
    with_traceback: bool, default=True
        Add the traceback to the log
    """
    logger.error(f"{error.__class__.__name__}: {' '.join(map(str, error.args))}")
    if with_traceback:
        for frame in format_tb(error.__traceback__):
            for line in frame.splitlines():
                if len(line.strip()) == 0:
                    continue
                logger.error(line)
