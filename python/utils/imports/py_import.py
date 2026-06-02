# =============================================================================
# Project: SOLIS_LIB
#
# Python dynamic import wrapper
#
# Author    Meltwin (github@meltwin.fr)
# Date      02/06/2026 (created 02/06/2026)
# Version   1.0.0
# Copyright Solis Forge | 2026
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
from logging import getLogger
from pathlib import Path
from importlib.util import spec_from_file_location, module_from_spec
from importlib import import_module as __import_module
from types import ModuleType
from typing import Any

import sys


# =============================================================================
class ModuleImportError(Exception):
    """
    Exception for module importing
    """


# =============================================================================
def __import_file(file: Path, name: str | None = None) -> tuple[str, ModuleType]:
    """
    Import the given Python module directory
    """
    # Check for file existance
    if not file.exists():
        raise ModuleImportError(f"File {file} does not exist")

    module_name = file.stem if name is None else name
    specs = spec_from_file_location(module_name, file.absolute().as_posix())
    if specs is None:
        raise ModuleImportError(f"Specs for file {file} could not be created")
    if specs.loader is None:
        raise ModuleNotFoundError(f"Loader for file {file} could not be created")
    module = module_from_spec(specs)
    getLogger("PyImport").debug(f"Importing module {module_name} from file {file}")
    sys.modules[module_name] = module
    specs.loader.exec_module(module)
    getLogger("PyImport").debug(f"Module {module_name} was imported")

    return module_name, __import_module(name=module_name)


# =============================================================================
def __import_directory(
    dir: Path, name: str | None = None
) -> tuple[str, ModuleType | dict[str, Any]]:
    """
    Import the given Python module directory
    """
    module_name = dir.stem if name is None else name

    # If __init__.py exist, only load this one
    if (init_file := dir.joinpath("__init__.py")).exists():
        return __import_file(init_file, module_name)

    # Recursive import of module
    n_imported = 0
    module_struct: dict[str, Any] = {}
    for file in dir.iterdir():
        n_imported += 1
        mod_name, out = (__import_directory if file.is_dir() else __import_file)(
            file,
            file.stem,
        )
        module_struct[mod_name] = out

    if n_imported == 0:
        raise ModuleImportError(f"No file found in directory {dir}")
    return module_name, module_struct


# =============================================================================
def import_module(file: Path, name: str | None = None) -> tuple[str, Any]:
    """
    Dynamically import a module into the current interpreter

    Parameters
    ----------
    file: Path
        The file or directory to import
    name: str, optional
        Name to import the module as
    """
    # If given path is a directory
    if file.is_dir():
        return __import_directory(file, name)
    else:
        return __import_file(file, name)
