#!/usr/bin/env python3
"""
Binary to .mem File Converter for Auriga RV32IMC
Converts raw binary files to .mem format for Verilator simulation

Usage:
    python3 hex_to_mem.py <input.bin> <output.mem>

Output format:
    - Hex values (lowercase)
    - 32-bit words (one per line)
    - Little-endian byte order
    - Padded to 1024 words (4KB) with zeros
"""

import sys
import os

def bin_to_mem(input_file: str, output_file: str):
    """Convert binary file to .mem format"""
    
    # Read binary file
    with open(input_file, 'rb') as f:
        data = f.read()
    
    print(f"[HEX_TO_MEM] Input: {input_file} ({len(data)} bytes)")
    
    # Pad to 4 KiB (1024 32-bit words).
    target_size = 1024 * 4
    if len(data) < target_size:
        padding_size = target_size - len(data)
        data = data + b'\x00' * padding_size
        print(f"[HEX_TO_MEM] Padded with {padding_size} bytes to {target_size}")
    elif len(data) > target_size:
        print(f"[HEX_TO_MEM] WARNING: Input exceeds 4KB, truncating")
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
    print(f"[HEX_TO_MEM] Memory words: {len(data)//4} (1024 total with padding)")
    print(f"[HEX_TO_MEM] Complete! ✓")

def main():
    if len(sys.argv) != 3:
        print("Usage: python3 hex_to_mem.py <input.bin> <output.mem>")
        sys.exit(1)
    
    input_file = sys.argv[1]
    output_file = sys.argv[2]
    
    if not os.path.exists(input_file):
        print(f"Error: Input file not found: {input_file}")
        sys.exit(1)
    
    try:
        bin_to_mem(input_file, output_file)
    except Exception as e:
        print(f"Error: {e}")
        sys.exit(1)

if __name__ == '__main__':
    main()
