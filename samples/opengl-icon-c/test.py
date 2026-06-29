"""
Render a rainbow cube to a BMP file using the native weaveffi shared library.

Usage:
    python test_native.py [output.bmp]

The shared library is resolved via WEAVEFFI_LIBRARY (takes priority) or by
looking for the platform default name inside the build/ subdirectory next to
this script.  Build it first with:

    cmake -B build samples/opengl-icon-c && cmake --build build
"""

import os
import sys
from pathlib import Path

# Point the generated binding at the local build/ folder unless the caller
# already set WEAVEFFI_LIBRARY to override.
if "WEAVEFFI_LIBRARY" not in os.environ:
    here = Path(__file__).resolve().parent
    import platform
    suffix = {"Darwin": "libweaveffi.dylib", "Windows": "weaveffi.dll"}.get(
        platform.system(), "libweaveffi.so"
    )
    os.environ["WEAVEFFI_LIBRARY"] = str(here / "build" / suffix)

# Add generated/python to the import path so the package is importable
# without installing it.
sys.path.insert(0, str(Path(__file__).resolve().parent / "generated" / "python"))

from generated.python import rainbow

WIDTH = 256
HEIGHT = 256

def main() -> None:
    out_path = sys.argv[1] if len(sys.argv) > 1 else "out.bmp"

    rc = rainbow.cube_initialize(WIDTH, HEIGHT)
    if rc != 0:
        print(f"error: initialize() returned {rc}", file=sys.stderr)
        sys.exit(1)

    bmp: bytes = rainbow.cube_render_bmp()
    rainbow.cube_finalize()

    Path(out_path).write_bytes(bmp)
    print(f"wrote {len(bmp)} bytes → {out_path}")


if __name__ == "__main__":
    main()
