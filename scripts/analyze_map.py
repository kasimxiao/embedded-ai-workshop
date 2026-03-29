#!/usr/bin/env python3
"""
Firmware MAP file analyzer for embedded projects.
Parses GCC linker map files and reports memory usage.

Usage: python3 analyze_map.py <map_file>
"""

import re
import sys
from collections import defaultdict


def parse_map_file(filepath):
    symbols = []
    current_section = None

    with open(filepath, 'r') as f:
        for line in f:
            # Match section headers like .text, .data, .bss, .rodata
            section_match = re.match(r'^(\.\w+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)', line)
            if section_match:
                current_section = section_match.group(1)

            # Match symbol entries
            sym_match = re.match(
                r'^\s+\.(\w+)\.(\w+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)',
                line
            )
            if sym_match:
                symbols.append({
                    'section': sym_match.group(1),
                    'name': sym_match.group(2),
                    'address': int(sym_match.group(3), 16),
                    'size': int(sym_match.group(4), 16),
                    'file': sym_match.group(5),
                })

    return symbols


def analyze(symbols):
    # Group by section
    sections = defaultdict(int)
    for sym in symbols:
        sections[sym['section']] += sym['size']

    # Flash usage (.text + .rodata)
    flash_used = sections.get('text', 0) + sections.get('rodata', 0)
    # RAM usage (.data + .bss)
    ram_used = sections.get('data', 0) + sections.get('bss', 0)

    print("=" * 60)
    print("MEMORY USAGE SUMMARY")
    print("=" * 60)

    print(f"\nFLASH (code + read-only data):")
    print(f"  .text   = {sections.get('text', 0):>8d} bytes")
    print(f"  .rodata = {sections.get('rodata', 0):>8d} bytes")
    print(f"  Total   = {flash_used:>8d} bytes ({flash_used/1024:.1f} KB)")

    print(f"\nRAM (variables):")
    print(f"  .data   = {sections.get('data', 0):>8d} bytes")
    print(f"  .bss    = {sections.get('bss', 0):>8d} bytes")
    print(f"  Total   = {ram_used:>8d} bytes ({ram_used/1024:.1f} KB)")

    # Top symbols by size
    sorted_syms = sorted(symbols, key=lambda s: s['size'], reverse=True)

    print(f"\nTOP 15 LARGEST SYMBOLS:")
    print(f"{'Name':<35} {'Section':<10} {'Size':>8} {'File':<20}")
    print("-" * 75)
    for sym in sorted_syms[:15]:
        print(f"{sym['name']:<35} {sym['section']:<10} {sym['size']:>8d} {sym['file']:<20}")

    # Optimization suggestions
    print(f"\nOPTIMIZATION SUGGESTIONS:")
    for sym in sorted_syms:
        if sym['section'] == 'data' and sym['size'] >= 64:
            print(f"  [RAM->Flash] {sym['name']} ({sym['size']} bytes) "
                  f"- Consider adding 'const' if read-only")


if __name__ == '__main__':
    if len(sys.argv) < 2:
        print(f"Usage: {sys.argv[0]} <map_file>")
        sys.exit(1)

    symbols = parse_map_file(sys.argv[1])
    analyze(symbols)
