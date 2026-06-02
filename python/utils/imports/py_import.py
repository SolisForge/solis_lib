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
from pathlib import Path
from importlib.util import spec_from_file_location, module_from_spec


# =============================================================================
class ModuleImportError(Exception):
    """
    Exception for module importing
    """


# =============================================================================
def __import_file(file: Path, name: str | None = None) -> None:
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
    specs.loader.exec_module(module)


# =============================================================================
def __import_directory(dir: Path, name: str | None = None) -> None:
    """
    Import the given Python module directory
    """
    module_name = dir.stem if name is None else name

    # If __init__.py exist, only load this one
    if (init_file := dir.joinpath("__init__.py")).exists():
        return __import_file(init_file, module_name)

    # Recursive import of module
    n_imported = 0
    for file in dir.iterdir():
        file_import_name = module_name + "." + file.stem
        n_imported += 1
        if file.is_dir():
            __import_directory(file, file_import_name)
        else:
            __import_file(file, file_import_name)

    if n_imported == 0:
        raise ModuleImportError(f"No file found in directory {dir}")


# =============================================================================
def import_module(file: Path, name: str | None = None) -> None:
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
