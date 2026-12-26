import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock


TOOLS = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(TOOLS))

import check_cache
import manage_engine


class CheckCacheTests(unittest.TestCase):
    def setUp(self):
        root = Path(self.enterContext(tempfile.TemporaryDirectory()))
        self.manual = root / "manual"
        self.enterContext(mock.patch.object(check_cache, "MANUAL", self.manual))
        self.enterContext(mock.patch.object(check_cache, "CACHE", root / "cache"))
        self.enterContext(mock.patch.object(check_cache, "_tool", return_value="version"))
        for folder in ("code", "manual/tools", "manual/schema", "manual/data"):
            (root / folder).mkdir(parents=True)

    def test_only_success_with_stable_inputs_is_reusable(self):
        def stamp(incremental=True):
            return check_cache.CheckStamp(
                "release", check_cache.python_inputs, incremental=incremental)

        source = self.manual / "tools" / "example.py"
        source.write_text("before")
        first = stamp()
        self.assertFalse(first.reused)
        source.write_text("edited")
        first.record_success()
        self.assertFalse(stamp().reused)
        stamp().record_success()
        self.assertTrue(stamp().reused)
        self.assertFalse(stamp(incremental=False).reused)
        self.assertFalse(stamp().reused)
        stamp().record_success()
        source.rename(source.with_name("renamed.py"))
        self.assertFalse(stamp().reused)

    def test_engine_edits_invalidate_extraction_but_not_isolated_release_tests(self):
        def release():
            return check_cache.CheckStamp("release", check_cache.python_inputs, incremental=True)

        def extraction():
            return check_cache.CheckStamp(
                "extract", check_cache.extraction_test_inputs, incremental=True)

        release().record_success()
        extraction().record_success()
        self.assertTrue(extraction().reused)
        (self.manual.parent / "code" / "new.cpp").write_text("int x;")
        self.assertFalse(extraction().reused)
        self.assertTrue(release().reused)
        extraction().record_success()
        (self.manual / "data" / "ini-keys.yaml").write_text("{}")
        self.assertFalse(extraction().reused)
        (self.manual / "schema" / "test.json").write_text("{}")
        self.assertFalse(release().reused)

    def test_cache_errors_fall_back_to_running_checks(self):
        with mock.patch.object(check_cache, "atomic_write_text", side_effect=PermissionError):
            stamp = check_cache.CheckStamp("test", lambda: "hash", incremental=True)
            stamp.record_success()
            self.assertFalse(stamp.path.exists())
        stamp.record_success()
        with mock.patch.object(Path, "read_bytes", side_effect=PermissionError):
            self.assertFalse(check_cache.CheckStamp("test", lambda: "hash", incremental=True).reused)
        unreadable = mock.Mock(side_effect=FileNotFoundError)
        self.assertFalse(check_cache.CheckStamp("test", unreadable, incremental=True).reused)

    def test_type_inputs_include_sources_declarations_and_installed_packages(self):
        site = self.manual / "site"
        shim = "astro-check.cmd" if os.name == "nt" else "astro-check"
        for name in (
            "src/page.astro", ".astro/content.d.ts", "dist/index.html",
            "node_modules/.package-lock.json", "node_modules/.bin/" + shim,
            "node_modules/@astrojs/check/package.json", "node_modules/typescript/package.json",
        ):
            path = site / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text("before")
        previous = check_cache.type_inputs()
        (site / "dist/index.html").write_text("rendered")
        self.assertEqual(previous, check_cache.type_inputs())
        for name in ("src/page.astro", ".astro/content.d.ts", "node_modules/.package-lock.json"):
            (site / name).write_text("edited")
            current = check_cache.type_inputs()
            self.assertNotEqual(previous, current)
            previous = current

    def test_diagnostics_follow_fresh_types_and_never_hide_a_sync_failure(self):
        declarations = self.manual / "generated.d.ts"
        calls = []

        def run(label, command, cwd):
            calls.append(command[-1])
            if command[-1] == "sync":
                declarations.write_text(content)
            return label, status[command[-1]], "", 0

        status = {"sync": 0, "check:types": 1}
        content = "first"
        with (
            mock.patch.object(check_cache, "type_inputs", side_effect=declarations.read_text),
            mock.patch.object(manage_engine, "run_capture", side_effect=run),
        ):
            self.assertEqual(manage_engine._incremental_types("node")[1], 1)
            status["check:types"] = 0
            self.assertEqual(manage_engine._incremental_types("node")[1], 0)
            self.assertIn("REUSED", manage_engine._incremental_types("node")[2])
            self.assertEqual(calls, ["sync", "check:types", "sync", "check:types", "sync"])
            content = "changed"
            self.assertEqual(manage_engine._incremental_types("node")[1], 0)
            self.assertEqual(calls[-2:], ["sync", "check:types"])
            status["sync"] = 1
            self.assertEqual(manage_engine._incremental_types("node")[1], 1)
            self.assertEqual(calls[-1], "sync")
