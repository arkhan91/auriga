#!/usr/bin/env python3
"""
Binary to .mem File Converter for Auriga RV32IMC
Converts raw binary files to .mem format for Verilator simulation

Usage:
    python3 hex_to_mem.py <input.bin> <output.mem> [--words N]

Output format:
    - Hex values (lowercase)
    - 32-bit words (one per line)
    - Little-endian byte order
    - Padded to 1024 words (4KB) with zeros, or to N words with --words N
      (an image larger than N words is then an error instead of being truncated)
"""

import sys
import os

def bin_to_mem(input_file: str, output_file: str, words: int = 0):
    """Convert binary file to .mem format"""
    
    # Read binary file
    with open(input_file, 'rb') as f:
        data = f.read()
    
    print(f"[HEX_TO_MEM] Input: {input_file} ({len(data)} bytes)")
    
    # Pad to 4 KiB (1024 32-bit words) unless --words gives another size.
    target_size = (words or 1024) * 4
    if words and len(data) > target_size:
        raise ValueError(f"image is {len(data)} bytes, larger than {target_size} bytes ({words} words)")
    if len(data) < target_size:
        padding_size = target_size - len(data)
        data = data + b'\x00' * padding_size
        print(f"[HEX_TO_MEM] Padded with {padding_size} bytes to {target_size}")
    elif len(data) > target_size:
        print(f"[HEX_TO_MEM] WARNING: Input exceeds 4KB, truncating (use --words N for a larger memory)")
        data = data[:target_size]
    
    # Convert to .mem format: 32-bit words, little-endian, hex
    with open(output_file, 'w') as f:
        for i in range(0, len(data), 4):
            # Extract 4-byte word (little-endian)
            if i + 4 <= len(data):
                word = int.from_bytes(data[i:i+4], byteorder='little')
                f.write(f'{word:08x}\n')
            else:
                # Handle partial word at end (shouldn't happen with padding)
                f.write('00000000\n')
    
    print(f"[HEX_TO_MEM] Output: {output_file}")
    print(f"[HEX_TO_MEM] Memory words: {len(data)//4} ({target_size//4} total with padding)")
    print(f"[HEX_TO_MEM] Complete! ✓")

def main():
    args = sys.argv[1:]
    words = 0
    if len(args) == 4 and args[2] == "--words" and args[3].isdigit():
        words = int(args[3])
        args = args[:2]
    if len(args) != 2:
        print("Usage: python3 hex_to_mem.py <input.bin> <output.mem> [--words N]")
        sys.exit(1)
    
    input_file = args[0]
    output_file = args[1]
    
    if not os.path.exists(input_file):
        print(f"Error: Input file not found: {input_file}")
        sys.exit(1)
    
    try:
        bin_to_mem(input_file, output_file, words)
    except Exception as e:
        print(f"Error: {e}")
        sys.exit(1)

if __name__ == '__main__':
    main()
