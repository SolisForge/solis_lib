# =============================================================================
# Project: SOLIS_LIB
#
# Import utilities for Python code
#
# Author    Meltwin (github@meltwin.fr)
# Date      12/07/2026 (created 12/07/2026)
# Version   1.0.0
# Copyright Solis Forge | 2026
#           Distributed under MIT License (https://opensource.org/licenses/MIT)
# =============================================================================
from importlib import import_module as __importmod
from importlib.util import spec_from_file_location, module_from_spec
from pathlib import Path
from types import ModuleType
import sys


# =============================================================================
def import_module(module_path: Path) -> tuple[str, ModuleType]:
    """
    Import a module from its path
    """
    name = module_path.stem
    modpath = Path(module_path)
    if module_path.is_dir():
        modpath = module_path.joinpath("__init__.py")

    # Test module existance
    if not modpath.exists():
        raise ImportError(f"Module {modpath} cannot be found")

    if (specs := spec_from_file_location(name, modpath)) is None:
        raise ImportError(f"Cannot generate module {name} specifications")
    if (loader := specs.loader) is None:
        raise ImportError(f"Loader for module {name} is None")
    module = module_from_spec(specs)
    loader.exec_module(module)
    sys.modules[name] = module
    return name, module
