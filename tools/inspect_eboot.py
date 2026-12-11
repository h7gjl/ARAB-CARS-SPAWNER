#!/usr/bin/env python3
"""Fingerprint a user-supplied, legally obtained decrypted PS4 EBOOT ELF.

This tool does not discover hooks, native addresses, or patch points. It only
records a reproducible binary identity and ELF load layout so a target profile
cannot accidentally be labelled CUSA00419/01.57 without matching evidence.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

ELF_HEADER = struct.Struct("<16sHHIQQQIHHHHHH")
PROGRAM_HEADER = struct.Struct("<IIQQQQQQ")
PT_LOAD = 1
EM_X86_64 = 62


def inspect(path: Path, title_id: str, version: str) -> dict:
    data = path.read_bytes()
    if len(data) < ELF_HEADER.size:
        raise ValueError("file is too small to contain an ELF64 header")

    fields = ELF_HEADER.unpack_from(data)
    ident = fields[0]
    if ident[:4] != b"\x7fELF":
        raise ValueError("input is not an ELF file; provide a decrypted ELF EBOOT")
    if ident[4] != 2:
        raise ValueError("expected ELFCLASS64")
    if ident[5] != 1:
        raise ValueError("expected little-endian ELF")
    if fields[2] != EM_X86_64:
        raise ValueError(f"unexpected ELF machine: {fields[2]} (expected x86_64)")

    entry = fields[4]
    phoff = fields[5]
    phentsize = fields[9]
    phnum = fields[10]
    if phentsize < PROGRAM_HEADER.size:
        raise ValueError("program header entry is smaller than ELF64 minimum")
    if phoff + phentsize * phnum > len(data):
        raise ValueError("program header table extends beyond end of file")

    loads = []
    for index in range(phnum):
        off = phoff + index * phentsize
        p_type, flags, p_offset, vaddr, _paddr, filesz, memsz, align = PROGRAM_HEADER.unpack_from(data, off)
        if p_type != PT_LOAD:
            continue
        if p_offset + filesz > len(data):
            raise ValueError(f"PT_LOAD segment {index} extends beyond end of file")
        loads.append({
            "index": index,
            "flags": flags,
            "file_offset": p_offset,
            "virtual_address": vaddr,
            "file_size": filesz,
            "memory_size": memsz,
            "alignment": align,
            "sha256": hashlib.sha256(data[p_offset:p_offset + filesz]).hexdigest(),
        })

    if not loads:
        raise ValueError("ELF contains no PT_LOAD segments")

    return {
        "schema": 1,
        "title_id": title_id,
        "game_version": version,
        "input_file": path.name,
        "file_size": len(data),
        "sha256": hashlib.sha256(data).hexdigest(),
        "elf": {
            "class": 64,
            "endianness": "little",
            "machine": "x86_64",
            "entry_point": f"0x{entry:x}",
            "program_header_count": phnum,
            "load_segments": loads,
        },
        "limitations": [
            "Fingerprint only; this does not prove the title ID or game version.",
            "No hook, native, signature, or patch address is inferred.",
            "A matching profile still requires independent analysis and runtime validation.",
        ],
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("eboot", type=Path, help="path to your own decrypted ELF EBOOT")
    parser.add_argument("--title-id", required=True, help="claimed title ID, e.g. CUSA00419")
    parser.add_argument("--version", required=True, help="claimed game version, e.g. 01.57")
    parser.add_argument("--output", type=Path, help="write JSON report to this path")
    args = parser.parse_args()

    try:
        report = inspect(args.eboot, args.title_id, args.version)
    except (OSError, ValueError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2

    rendered = json.dumps(report, indent=2) + "\n"
    if args.output:
        args.output.write_text(rendered, encoding="utf-8")
    else:
        sys.stdout.write(rendered)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
