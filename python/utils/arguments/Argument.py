# =============================================================================
# Project: SOLIS_LIB
#
# This file describes the argument object that will be used for argument parser
# automatic building.
#
# Author    Meltwin (github@meltwin.fr)
# Date      20/10/2025 (created 20/10/2025)
# Version   1.0.0
# Copyright Solis Forge | 2025
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
from argparse import ArgumentParser
from functools import cached_property
from typing import Generic, Optional, Type, TypeVar

_T = TypeVar("_T")


# =============================================================================
class TypedArgument(Generic[_T]):
    """
    Object that stores data about a command line argument.
    """

    _IS_ARGUMENT = True

    # -------------------------------------------------------------------------
    def __init__(
        self,
        name: str,
        default: Optional[_T] = None,
        description: Optional[str] = None,
        **kwargs,
    ):
        """
        Constructor of the Argument class.

        Parameters
        ----------
        name: str
            The name of the parameter. Could be either the positional
            parameter name (e.g. file) or the option name (e.g. -i, -o, ...)
        default: _T, optional
            The default value for this argument
        description:
            The description of this argument. It will be used in the help menu
        """
        # Base elements of an argument
        self._name = name
        self._default = default
        self._desc = description
        self.dest = self._name
        self._value: Optional[_T] = None
        self.root = ""
        if default is not None:
            self._value = default
        self._arg_kwargs = kwargs

        # Define whether it is a positional or option argument
        self._positional = not self._name.startswith("-")

    def __repr__(self):
        return f"Argument[{self.type.__name__}] {self.root}/{self.dest} ({self.value})"

    # =========================================================================
    #                         Fields Getters / Setters
    # =========================================================================
    @cached_property
    def name(self) -> str:
        return self._name

    # -------------------------------------------------------------------------
    @property
    def value(self) -> _T:
        return self._value

    # -------------------------------------------------------------------------
    @value.setter
    def value(self, v: _T) -> None:
        self._value = v

    # -------------------------------------------------------------------------
    @cached_property
    def type(self) -> Type[_T]:
        self.type = self.__orig_class__.__args__[0]
        return self.type

    # -------------------------------------------------------------------------
    @cached_property
    def default(self) -> _T:
        return self._default

    # -------------------------------------------------------------------------
    @cached_property
    def desc(self) -> Optional[str]:
        return self._desc

    # -------------------------------------------------------------------------
    @cached_property
    def is_positional(self) -> bool:
        return self._positional

    # =========================================================================
    #                         Argument generation
    # =========================================================================
    def generate_parser(self, parser: ArgumentParser) -> None:
        """
        Configure the ArgumentParser with the given argument.

        Parameters
        ----------
        parser: ArgumentParser
            The parser instance to complete
        """
        args = []
        kwargs = {
            **self._arg_kwargs,
            "type": self.type,
            "default": self.default,
            "help": self.desc,
        }

        if self.is_positional:
            args.append(f"{self.root}/{self.dest}")
            kwargs["metavar"] = self.name
        else:
            args.append(self.name)
            kwargs["dest"] = f"{self.root}/{self.dest}"

        # For boolean, special store true
        if self.type is bool:
            kwargs["action"] = "store_true"
            kwargs["default"] = False
            kwargs.pop("type")

        parser.add_argument(
            *args,
            **kwargs,
        )


# =============================================================================
#                          Quick writing of arguments
# =============================================================================
# noinspection PyPep8Naming
def Argument(default: _T, name: str, **kwargs) -> TypedArgument[_T]:
    return TypedArgument[type(default)](name, default=default, **kwargs)
