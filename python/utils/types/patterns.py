# =============================================================================
# Project: SOLIS_LIB
#
#
#
# Author    Meltwin (github@meltwin.fr)
# Date      07/11/2025 (created 07/11/2025)
# Version   1.0.0
# Copyright Solis Forge | 2025
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
from typing import Callable, Generic, TypeVar

_T = TypeVar("_T")


# =============================================================================
class LazyInit(Generic[_T]):
    """
    Lazy-initialization of an object through a lambda.
    """

    # -------------------------------------------------------------------------
    def __init__(self, factory: Callable[[], _T]):
        self._instance: _T | None = None
        self._factory = factory

    # -------------------------------------------------------------------------
    def get(self) -> _T:
        """
        Initialize the object if not done before and returns its instance.
        """
        if self._instance is None:
            self._instance = self._factory()
        return self._instance

    # -------------------------------------------------------------------------
    def __call__(self) -> _T:
        """
        Shorthand to use the lazy initialization without using the .get()
        function.
        """
        return self.get()
