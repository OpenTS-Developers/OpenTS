from pathlib import Path
import sys
import tempfile
import unittest


TOOLS = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(TOOLS))

import extract
import ini_inventory


class InventoryRangeTests(unittest.TestCase):
    def test_scoped_search_keeps_receivers_nested_calls_and_offsets(self):
        source = extract.strip_comments(
            'ini.Get_Int(section, "First", 0); skip();\n'
            'value = ini /* ; */ .\n TGet_Value<int>(section, "Outer",\n'
            '    Get_Int(ini, section, "Inner", 0));\n'
            'print(";"); // Get_Int(ignored)\n'
            'return rules.Get_Bool(section, "Last", true)')

        def matches(iterator):
            return [(match.span(), match.groupdict()) for match in iterator]

        self.assertEqual(matches(ini_inventory._accessor_calls(source)),
                         matches(extract.GET_CALL_RE.finditer(source)))

    def test_function_spans_preserve_multiline_headers_and_nested_blocks(self):
        source = (
            'namespace Detail { void Decl();\n'
            'bool Reader::Read_INI(\n INI & ini) const noexcept\n'
            '{ if (ok) { print("}"); } return true; }\n'
            'void Next() { read(); } }')
        self.assertEqual(ini_inventory.function_spans(source), [
            (source.index("{ if"), source.index("}\n"), "Reader::Read_INI"),
            (source.index("{ read"), source.index("} }"), "Next"),
        ])


class RecursiveReaderDiscoveryTests(unittest.TestCase):
    def test_new_nested_read_ini_class_is_discovered_without_manifest_edit(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            source = root / "nested" / "reader.cpp"
            source.parent.mkdir()
            source.write_text(
                'bool NewReader::Read_INI(CCINIClass const & ini) '
                '{ Value = ini.Get_Int(Name(), "NewSetting", Value); return true; }',
                encoding="latin-1",
            )
            units = ini_inventory.discover_read_ini_units(
                root,
                {"version": 1, "reader_exclusions": [], "site_exclusions": []},
                configured=(),
            )
        self.assertEqual(units, [("nested/reader.cpp", "NewReader")])


if __name__ == "__main__":
    unittest.main()
