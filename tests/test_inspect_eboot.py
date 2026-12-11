import importlib.util
import struct
import tempfile
import unittest
from pathlib import Path

MODULE_PATH = Path(__file__).resolve().parents[1] / "tools" / "inspect_eboot.py"
SPEC = importlib.util.spec_from_file_location("inspect_eboot", MODULE_PATH)
MODULE = importlib.util.module_from_spec(SPEC)
assert SPEC.loader is not None
SPEC.loader.exec_module(MODULE)


def make_elf() -> bytes:
    ident = b"\x7fELF" + bytes([2, 1, 1, 0]) + bytes(8)
    header_size = MODULE.ELF_HEADER.size
    phoff = header_size
    phentsize = MODULE.PROGRAM_HEADER.size
    phnum = 1
    payload = b"ARAB-CARS-TEST"
    payload_offset = phoff + phentsize
    header = MODULE.ELF_HEADER.pack(
        ident, 2, MODULE.EM_X86_64, 1, 0x400000,
        phoff, 0, 0, header_size, phentsize, phnum, 0, 0, 0
    )
    program = MODULE.PROGRAM_HEADER.pack(
        MODULE.PT_LOAD, 5, payload_offset, 0x400000, 0,
        len(payload), len(payload), 0x1000
    )
    return header + program + payload


class InspectEbootTests(unittest.TestCase):
    def test_valid_elf_identity(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "EBOOT.ELF"
            path.write_bytes(make_elf())
            result = MODULE.inspect(path, "CUSA00419", "01.57")
            self.assertEqual(result["title_id"], "CUSA00419")
            self.assertEqual(result["game_version"], "01.57")
            self.assertEqual(result["elf"]["machine"], "x86_64")
            self.assertEqual(len(result["elf"]["load_segments"]), 1)

    def test_rejects_non_elf(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "bad.bin"
            path.write_bytes(b"not an elf")
            with self.assertRaises(ValueError):
                MODULE.inspect(path, "CUSA00419", "01.57")

    def test_rejects_truncated_segment(self):
        data = bytearray(make_elf())
        # Corrupt p_filesz so the PT_LOAD range runs past EOF.
        struct.pack_into("<Q", data, MODULE.ELF_HEADER.size + 32, 0x100000)
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "bad.elf"
            path.write_bytes(data)
            with self.assertRaises(ValueError):
                MODULE.inspect(path, "CUSA00419", "01.57")


if __name__ == "__main__":
    unittest.main()
