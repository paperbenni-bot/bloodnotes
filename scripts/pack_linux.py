#!/usr/bin/env python3
"""Packs the Linux launcher, real binary and libpdfium.so into one executable.

Layout: [launcher ELF][real binary][libpdfium.so][48-byte footer]
The footer format is mirrored by linux/launcher.c (BnPackFooter).
"""

import hashlib
import os
import struct
import sys

MAGIC = b"BNWRAP01"
FOOTER = struct.Struct("<8sQQQQQ")


def main() -> int:
    if len(sys.argv) != 5:
        print(f"usage: {sys.argv[0]} LAUNCHER BINARY LIBPDFIUM OUTPUT", file=sys.stderr)
        return 2
    launcher, bin_path, lib_path, output = sys.argv[1:]
    with open(launcher, "rb") as f:
        launcher_bytes = f.read()
    with open(bin_path, "rb") as f:
        bin_bytes = f.read()
    with open(lib_path, "rb") as f:
        lib_bytes = f.read()
    digest = hashlib.sha256()
    digest.update(bin_bytes)
    digest.update(lib_bytes)
    cache_id = int.from_bytes(digest.digest()[:8], "little") or 1
    bin_off = len(launcher_bytes)
    lib_off = bin_off + len(bin_bytes)
    footer = FOOTER.pack(MAGIC, bin_off, len(bin_bytes), lib_off, len(lib_bytes), cache_id)
    assert len(footer) == 48
    tmp = output + ".tmp"
    with open(tmp, "wb") as out:
        out.write(launcher_bytes)
        out.write(bin_bytes)
        out.write(lib_bytes)
        out.write(footer)
    os.chmod(tmp, 0o755)
    os.replace(tmp, output)
    print(
        f"packed {output}: launcher={len(launcher_bytes)} bin={len(bin_bytes)} "
        f"lib={len(lib_bytes)} cache={cache_id:016x}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
