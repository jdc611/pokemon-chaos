#!/usr/bin/env python3
"""Create and verify a BPS delta between a supplied, matching V3 build and Nocthar.
Only the delta is written. No base or patched ROM is included in the artifact.
"""
import argparse, hashlib, struct, zlib
from pathlib import Path

def vint(n):
    assert n>=0
    out=bytearray()
    while True:
        b=n&127;n>>=7
        if not n:return bytes(out)+bytes([b|128])
        out.append(b);n-=1

def read_vint(p,i):
    v=0;s=1
    while True:
        b=p[i];i+=1;v+=(b&127)*s
        if b&128:return v,i
        s<<=7;v+=s

def signed(n):return (abs(n)<<1)|(n<0)
def unsigned(n):return -(n>>1) if n&1 else n>>1

def make(source,target):
    # Sparse source index, so relocated identical data is copied from the user's base.
    stride=16; width=16; index={}
    for i in range(0,len(source)-width+1,stride):
        key=source[i:i+width]
        if key not in index:index[key]=i
    out=bytearray(b'BPS1'+vint(len(source))+vint(len(target))+vint(0))
    pos=0;src_rel=0;lit=bytearray()
    def emit_lit():
        if lit:
            out.extend(vint(((len(lit)-1)<<2)|1));out.extend(lit);lit.clear()
    def match(a,b):
        limit=min(len(source)-a,len(target)-b);n=0
        while n+4096<=limit and source[a+n:a+n+4096]==target[b+n:b+n+4096]:n+=4096
        while n+64<=limit and source[a+n:a+n+64]==target[b+n:b+n+64]:n+=64
        while n<limit and source[a+n]==target[b+n]:n+=1
        return n
    while pos<len(target):
        if pos<len(source) and source[pos:pos+width]==target[pos:pos+width]:
            n=match(pos,pos)
            if n:
                emit_lit();out.extend(vint((n-1)<<2));pos+=n;continue
        off=index.get(target[pos:pos+width])
        if off is not None:
            n=match(off,pos)
            if n>=width:
                emit_lit();out.extend(vint(((n-1)<<2)|2));out.extend(vint(signed(off-src_rel)));src_rel=off+n;pos+=n;continue
        # short local matches still benefit from SourceRead.
        if pos<len(source) and source[pos]==target[pos]:
            n=match(pos,pos)
            if n>=4:
                emit_lit();out.extend(vint((n-1)<<2));pos+=n;continue
        lit.append(target[pos]);pos+=1
    emit_lit()
    out.extend(struct.pack('<II',zlib.crc32(source)&0xffffffff,zlib.crc32(target)&0xffffffff));out.extend(struct.pack('<I',zlib.crc32(out)&0xffffffff))
    return bytes(out)

def apply(source,p):
    assert p[:4]==b'BPS1'
    assert struct.unpack('<I',p[-4:])[0]==zlib.crc32(p[:-4])&0xffffffff
    ssize,i=read_vint(p,4);tsize,i=read_vint(p,i);msize,i=read_vint(p,i);i+=msize
    assert ssize==len(source) and struct.unpack('<I',p[-12:-8])[0]==zlib.crc32(source)&0xffffffff
    output=bytearray();src_rel=0;tgt_rel=0
    while i<len(p)-12:
        a,i=read_vint(p,i);mode=a&3;n=(a>>2)+1
        if mode==0:output.extend(source[len(output):len(output)+n])
        elif mode==1:output.extend(p[i:i+n]);i+=n
        elif mode==2:
            delta,i=read_vint(p,i);src_rel+=unsigned(delta);assert 0<=src_rel<=len(source)-n;output.extend(source[src_rel:src_rel+n]);src_rel+=n
        else:
            delta,i=read_vint(p,i);tgt_rel+=unsigned(delta)
            for _ in range(n):output.append(output[tgt_rel]);tgt_rel+=1
    assert len(output)==tsize and struct.unpack('<I',p[-8:-4])[0]==zlib.crc32(output)&0xffffffff
    return bytes(output)

def main():
    ap=argparse.ArgumentParser();ap.add_argument('source',type=Path);ap.add_argument('target',type=Path);ap.add_argument('output',type=Path);ap.add_argument('--expected-source-sha256',required=True);a=ap.parse_args()
    s=a.source.read_bytes();t=a.target.read_bytes();assert hashlib.sha256(s).hexdigest()==a.expected_source_sha256,'Supplied baseline does not match the verified V3 ROM.'
    patch=make(s,t);assert apply(s,patch)==t
    a.output.write_bytes(patch)
    print(f'PASS: validated {len(patch)}-byte BPS delta; target SHA-256 {hashlib.sha256(t).hexdigest()}')
if __name__=='__main__':main()
