#!/usr/bin/env python3
"""Reference ICZ/IYS container implementation. Python 3.9+, stdlib only."""
from __future__ import annotations
import argparse, hashlib, json, os, struct, sys, zlib
from pathlib import Path, PurePosixPath

CHUNK=65536
MAX_MANIFEST=64*1024*1024
MAX_ENTRIES=1_000_000
ICZ_MAGIC=b'ICZPKG1\0'
IYS_MAGIC=b'IYSAPP1\0'
HEADER=struct.Struct('>8sHHIQQ') # magic, version, mode/flags, count, manifest bytes, payload bytes
ARCH={'x86_64':1,'arm32':2,'arm64':3,'riscv32':4,'riscv64':5}
ARCH_NAMES={v:k for k,v in ARCH.items()}

def sha(b): return hashlib.sha256(b).hexdigest()
def safe_name(name):
    if not isinstance(name,str) or not name or '\\' in name or '\x00' in name: raise ValueError('invalid path')
    p=PurePosixPath(name)
    if p.is_absolute() or any(x in ('..','.') for x in p.parts) or ':' in p.parts[0]: raise ValueError('unsafe path: '+name)
    return str(p)
def canonical(obj): return json.dumps(obj,sort_keys=True,separators=(',',':'),ensure_ascii=False).encode('utf-8')
def write_container(path, magic, mode, manifest, payload):
    m=canonical(manifest)
    if len(m)>MAX_MANIFEST: raise ValueError('manifest too large')
    count=len(manifest.get('entries',manifest.get('sections',[])))
    with open(path,'wb') as f:
        f.write(HEADER.pack(magic,1,mode,count,len(m),len(payload))); f.write(m); f.write(payload)
def read_container(path, expected):
    size=os.path.getsize(path)
    with open(path,'rb') as f:
        raw=f.read(HEADER.size)
        if len(raw)!=HEADER.size: raise ValueError('truncated header')
        magic,ver,mode,count,mlen,plen=HEADER.unpack(raw)
        if magic!=expected or ver!=1: raise ValueError('unsupported magic/version')
        if mlen>MAX_MANIFEST or count>MAX_ENTRIES or HEADER.size+mlen+plen!=size: raise ValueError('invalid container lengths')
        m=f.read(mlen); payload=f.read(plen)
    try: doc=json.loads(m.decode('utf-8'))
    except Exception as e: raise ValueError('invalid manifest') from e
    entries=doc.get('entries',doc.get('sections',[]))
    if not isinstance(entries,list) or len(entries)!=count: raise ValueError('entry count mismatch')
    return mode,doc,payload

def add_blob(payload, data, codec):
    packed=zlib.compress(data,9) if codec=='zlib' else data
    off=len(payload); payload.extend(packed)
    return {'offset':off,'stored':len(packed),'size':len(data),'codec':codec,'sha256':sha(data)}
def get_blob(payload, ref, max_size=1<<34):
    off,stored,n=ref.get('offset'),ref.get('stored'),ref.get('size')
    if not all(isinstance(x,int) and x>=0 for x in (off,stored,n)) or n>max_size or off+stored>len(payload): raise ValueError('invalid blob bounds')
    b=payload[off:off+stored]
    codec=ref.get('codec')
    if codec=='zlib':
        try:
            d=zlib.decompressobj(); out=d.decompress(b,n+1)
            if len(out)>n or d.unconsumed_tail or not d.eof: raise ValueError('invalid compressed stream')
            out+=d.flush()
        except zlib.error as exc:
            raise ValueError('invalid compressed stream') from exc
    elif codec=='raw': out=b
    else: raise ValueError('unknown codec')
    if len(out)!=n or sha(out)!=ref.get('sha256'): raise ValueError('blob integrity mismatch')
    return out

def icz_pack(src,dst,mode):
    src=Path(src); files=sorted(p for p in src.rglob('*') if p.is_file())
    payload=bytearray(); entries=[]; dedup={}
    for p in files:
        rel=safe_name(p.relative_to(src).as_posix()); refs=[]; data=p.read_bytes()
        for i in range(0,len(data),CHUNK):
            chunk=data[i:i+CHUNK]; h=sha(chunk)
            if mode=='lufc' and h in dedup:
                ref=dict(dedup[h]); ref['shared']=True
            else:
                ref=add_blob(payload,chunk,'zlib' if mode=='ncom' else 'raw')
                if mode=='lufc': dedup[h]=dict(ref)
            refs.append(ref)
        entries.append({'path':rel,'kind':'file','size':len(data),'sha256':sha(data),'chunks':refs})
    manifest={'format':'ICZ','version':1,'mode':mode.upper(),'chunk_size':CHUNK,'entries':entries}
    write_container(dst,ICZ_MAGIC,1 if mode=='lufc' else 2,manifest,payload)

def icz_verify(path):
    mode,doc,payload=read_container(path,ICZ_MAGIC)
    if doc.get('format')!='ICZ' or doc.get('version')!=1 or doc.get('mode') not in ('LUFC','NCOM') or mode != (1 if doc.get('mode')=='LUFC' else 2): raise ValueError('invalid ICZ manifest')
    seen=set()
    for e in doc['entries']:
        name=safe_name(e['path'])
        if name in seen: raise ValueError('duplicate path')
        seen.add(name); whole=bytearray()
        for c in e['chunks']: whole.extend(get_blob(payload,c))
        if len(whole)!=e['size'] or sha(whole)!=e['sha256']: raise ValueError('file integrity mismatch: '+name)
    return doc

def icz_extract(path,dst):
    mode,doc,payload=read_container(path,ICZ_MAGIC); icz_verify(path)
    base=Path(dst).resolve(); base.mkdir(parents=True,exist_ok=True)
    for e in doc['entries']:
        target=(base/safe_name(e['path'])).resolve()
        if base not in target.parents: raise ValueError('path escapes destination')
        target.parent.mkdir(parents=True,exist_ok=True)
        target.write_bytes(b''.join(get_blob(payload,c) for c in e['chunks']))

def iys_pack(dst, app_id, name, version, code, arch, resources, metadata):
    return iys_pack_multi(dst,app_id,name,version,[(arch,code)],resources,metadata)

def iys_pack_multi(dst, app_id, name, version, code_slices, resources, metadata):
    if not code_slices: raise ValueError('at least one code slice is required')
    arches=[]; payload=bytearray(); sections=[]
    for arch,code in code_slices:
        if arch not in ARCH: raise ValueError('unsupported architecture: '+arch)
        if arch in arches: raise ValueError('duplicate architecture slice: '+arch)
        arches.append(arch)
        code_ref=add_blob(payload,Path(code).read_bytes(),'raw')
        sections.append({'kind':'code','architecture':arch,'name':'main','blob':code_ref})
    for logical,file in resources:
        logical=safe_name(logical); ref=add_blob(payload,Path(file).read_bytes(),'raw')
        sections.append({'kind':'resource','name':logical,'blob':ref})
    manifest={'format':'IYS','version':1,'application':{'id':app_id,'name':name,'version':version,'entry':'main'},'architectures':arches,'dependencies':[],'metadata':metadata or {},'sections':sections}
    write_container(dst,IYS_MAGIC,0,manifest,payload)

def iys_verify(path):
    mode,doc,payload=read_container(path,IYS_MAGIC)
    if doc.get('format')!='IYS' or doc.get('version')!=1: raise ValueError('invalid IYS manifest')
    app=doc.get('application',{})
    if not all(isinstance(app.get(k),str) and app[k] for k in ('id','name','version','entry')): raise ValueError('missing application metadata')
    archs=doc.get('architectures')
    if not isinstance(archs,list) or not archs or any(a not in ARCH for a in archs): raise ValueError('invalid architecture list')
    names=set(); entry_found=False
    for s in doc['sections']:
        kind=s.get('kind')
        if kind=='code':
            if s.get('architecture') not in archs: raise ValueError('code slice architecture not declared')
            if s.get('name')==app['entry']: entry_found=True
        elif kind=='resource':
            n=safe_name(s.get('name'))
            if n in names: raise ValueError('duplicate resource')
            names.add(n)
        else: raise ValueError('unknown section kind')
        get_blob(payload,s.get('blob',{}))
    if not entry_found: raise ValueError('entry point slice missing')
    return doc

def iys_extract_resources(path,dst):
    mode,doc,payload=read_container(path,IYS_MAGIC); iys_verify(path)
    base=Path(dst).resolve(); base.mkdir(parents=True,exist_ok=True)
    for s in doc['sections']:
        if s['kind']=='resource':
            target=(base/safe_name(s['name'])).resolve()
            if base not in target.parents: raise ValueError('path escapes destination')
            target.parent.mkdir(parents=True,exist_ok=True); target.write_bytes(get_blob(payload,s['blob']))

def main():
    p=argparse.ArgumentParser(prog='ixs-container',description='ICZ and IYS format tools')
    sub=p.add_subparsers(dest='cmd',required=True)
    a=sub.add_parser('icz-pack'); a.add_argument('source'); a.add_argument('output'); a.add_argument('--mode',choices=['lufc','ncom'],required=True)
    a=sub.add_parser('icz-verify'); a.add_argument('package')
    a=sub.add_parser('icz-extract'); a.add_argument('package'); a.add_argument('destination')
    a=sub.add_parser('iys-pack'); a.add_argument('output'); a.add_argument('--id',required=True); a.add_argument('--name',required=True); a.add_argument('--version',required=True); a.add_argument('--arch',choices=sorted(ARCH)); a.add_argument('--code'); a.add_argument('--slice',action='append',default=[],metavar='ARCH=FILE'); a.add_argument('--resource',action='append',default=[],metavar='NAME=FILE'); a.add_argument('--metadata',default='{}')
    a=sub.add_parser('iys-verify'); a.add_argument('application')
    a=sub.add_parser('iys-resources'); a.add_argument('application'); a.add_argument('destination')
    x=p.parse_args()
    try:
        if x.cmd=='icz-pack': icz_pack(x.source,x.output,x.mode); print('ICZ package created')
        elif x.cmd=='icz-verify': print(json.dumps(icz_verify(x.package),indent=2,ensure_ascii=False))
        elif x.cmd=='icz-extract': icz_extract(x.package,x.destination); print('ICZ extracted')
        elif x.cmd=='iys-pack':
            rs=[]
            for v in x.resource:
                if '=' not in v: raise ValueError('resource must be NAME=FILE')
                rs.append(tuple(v.split('=',1)))
            slices=[]
            for v in x.slice:
                if '=' not in v: raise ValueError('slice must be ARCH=FILE')
                slices.append(tuple(v.split('=',1)))
            if x.code or x.arch:
                if not x.code or not x.arch: raise ValueError('use --code and --arch together')
                slices.append((x.arch,x.code))
            iys_pack_multi(x.output,x.id,x.name,x.version,slices,rs,json.loads(x.metadata)); print('IYS application created')
        elif x.cmd=='iys-verify': print(json.dumps(iys_verify(x.application),indent=2,ensure_ascii=False))
        elif x.cmd=='iys-resources': iys_extract_resources(x.application,x.destination); print('IYS resources extracted')
    except Exception as e: print('error:',e,file=sys.stderr); return 2
    return 0
if __name__=='__main__': raise SystemExit(main())
