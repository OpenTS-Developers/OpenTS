"""Remember successful checks whose inputs can be identified without Git history."""

import hashlib
import importlib.metadata
import os
from pathlib import Path
import shutil
import subprocess
import sys

from io_utils import atomic_write_text


MANUAL = Path(__file__).resolve().parents[1]
CACHE = MANUAL.parent / ".cache" / "manual"


def _raise(error):
    raise error


def _files(root, exclude=()):
    for folder, directories, names in root.walk(on_error=_raise):
        directories[:] = sorted(
            name for name in directories
            if name != "__pycache__" and (folder != root or name not in exclude))
        for name in sorted(names):
            yield folder / name


def _digest(paths, *settings):
    digest = hashlib.sha256(repr(settings).encode())
    for path in paths:
        digest.update(os.fsencode(path) + b"\0")
        digest.update(hashlib.sha256(path.read_bytes()).digest())
    return digest.hexdigest()


def _tool(command):
    return shutil.which(command), subprocess.check_output([command, "--version"])


def python_inputs(*extra_roots):
    packages = tuple(importlib.metadata.version(name) for name in (
        "PyYAML", "semantic-version", "jsonschema"))
    return _digest([
        *_files(MANUAL / "tools"),
        *_files(MANUAL / "schema"),
        *(path for root in extra_roots for path in _files(root)),
    ], sys.executable, sys.version, packages, _tool("git"))


def extraction_test_inputs():
    return python_inputs(MANUAL.parent / "code", MANUAL / "data")


def type_inputs():
    site = MANUAL / "site"
    installed = site / "node_modules" / ".package-lock.json"
    # Astro sync validates content and regenerates the declarations before reuse.
    return _digest([
        Path(__file__),
        *_files(site, {"node_modules", ".astro", "dist"}),
        *_files(MANUAL / "schema"),
        *(path for path in _files(site / ".astro") if path.name.endswith(".ts")),
        installed,
        site / "node_modules" / ".bin" / ("astro-check.cmd" if os.name == "nt" else "astro-check"),
        site / "node_modules" / "@astrojs" / "check" / "package.json",
        site / "node_modules" / "typescript" / "package.json",
    ], installed.stat().st_mtime_ns, _tool("node"))


class CheckStamp:
    def __init__(self, name, inputs, *, incremental):
        self.path = CACHE / name
        self.inputs = inputs
        self.before = self._snapshot()
        self.reused = self._reuse(incremental)

    def _snapshot(self):
        try:
            return self.inputs()
        except (OSError, subprocess.SubprocessError, importlib.metadata.PackageNotFoundError):
            return None

    def _reuse(self, incremental):
        try:
            if incremental and self.before and self.path.read_bytes() == self.before.encode():
                return True
            # A failed forced run must not leave the previous success in place.
            self.path.unlink(missing_ok=True)
        except OSError:
            pass
        return False

    def record_success(self):
        if self.reused or self.before is None or self.before != self._snapshot():
            return
        try:
            atomic_write_text(self.path, self.before)
        except OSError:
            pass
