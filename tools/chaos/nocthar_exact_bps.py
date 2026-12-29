#!/usr/bin/env python3
"""Build BPS from block fingerprints of a user's existing ROM, not ROM bytes.

The runner has the modified build and the user's non-reversible block hashes.
The client must verify the BPS against the exact source and target SHA-256.
"""
import argparse
import hashlib
import json
import struct
import zlib
from pathlib import Path

BLOCK = 32
DIGEST = 8

def hash_block(block):
    return hashlib.blake2b(block, digest_size=DIGEST).digest()

def vint(n):
    if n < 0: raise ValueError("Negative BPS integer")
    out = bytearray()
    while True:
        b = n & 127
        n >>= 7
        if not n:
            out.append(b | 128)
            return bytes(out)
        out.append(b)
        n -= 1

def signed(n):
    return (abs(n) << 1) | (n < 0)

def build(index_bytes, source_size, source_crc, target):
    assert source_size % BLOCK == 0
    assert len(index_bytes) == source_size // BLOCK * DIGEST
    hashes = [index_bytes[i:i+DIGEST] for i in range(0,len(index_bytes),DIGEST)]
    lookup = {}
    for i, h in enumerate(hashes):
        lookup.setdefault(h, i)
    out = bytearray(b"BPS1" + vint(source_size) + vint(len(target)) + vint(0))
    pos = 0
    source_cursor = 0
    literal = bytearray()
    source_bytes = 0
    literal_bytes = 0

    def emit_literals():
        nonlocal literal_bytes
        if not literal: return
        out.extend(vint(((len(literal)-1) << 2) | 1))
        out.extend(literal)
        literal_bytes += len(literal)
        literal.clear()

    while pos < len(target):
        if pos + BLOCK > len(target):
            literal.extend(target[pos:])
            break
        h = hash_block(target[pos:pos+BLOCK])
        idx = lookup.get(h)
        if idx is None:
            literal.append(target[pos])
            pos += 1
            continue
        # Prefer the current source cursor or the same offset for repeated blocks.
        for candidate in (source_cursor, pos):
            if candidate % BLOCK == 0 and candidate < source_size and hashes[candidate//BLOCK] == h:
                idx = candidate//BLOCK
                break
        off = idx * BLOCK
        n = BLOCK
        while idx+n//BLOCK < len(hashes) and pos+n+BLOCK <= len(target):
            if hash_block(target[pos+n:pos+n+BLOCK]) != hashes[idx+n//BLOCK]:
                break
            n += BLOCK
        emit_literals()
        if off == pos:
            out.extend(vint((n-1) << 2))
        else:
            out.extend(vint(((n-1) << 2) | 2))
            out.extend(vint(signed(off-source_cursor)))
            source_cursor = off+n
        source_bytes += n
        pos += n
    emit_literals()
    out.extend(struct.pack("<II",source_crc,zlib.crc32(target)&0xffffffff))
    out.extend(struct.pack("<I",zlib.crc32(out)&0xffffffff))
    assert source_bytes+literal_bytes == len(target)
    return bytes(out), source_bytes, literal_bytes

def main():
    p=argparse.ArgumentParser()
    p.add_argument("index_dir",type=Path)
    p.add_argument("target",type=Path)
    p.add_argument("output",type=Path)
    p.add_argument("--source-size",type=int,required=True)
    p.add_argument("--source-crc32",type=lambda s:int(s,16),required=True)
    p.add_argument("--source-sha256",required=True)
    p.add_argument("--index-sha256",required=True)
    a=p.parse_args()
    parts=sorted(a.index_dir.glob("base-index-*.zpart"))
    assert parts
    packed=b"".join(x.read_bytes() for x in parts)
    assert hashlib.sha256(packed).hexdigest()==a.index_sha256
    index=zlib.decompress(packed)
    target=a.target.read_bytes()
    patch,reference_bytes,literal_bytes=build(index,a.source_size,a.source_crc32,target)
    a.output.write_bytes(patch)
    info={"source_sha256":a.source_sha256,"source_crc32":f"{a.source_crc32:08x}","source_size":a.source_size,
          "target_sha256":hashlib.sha256(target).hexdigest(),"target_crc32":f"{zlib.crc32(target)&0xffffffff:08x}",
          "target_size":len(target),"patch_sha256":hashlib.sha256(patch).hexdigest(),"patch_size":len(patch),
          "source_reference_bytes":reference_bytes,"literal_bytes":literal_bytes,
          "validation":"Apply to the exact source ROM locally and verify target SHA-256 before use."}
    a.output.with_suffix(".json").write_text(json.dumps(info,indent=2)+"\n")
    print(json.dumps(info,indent=2))

if __name__ == "__main__":
    main()
