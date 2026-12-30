import os
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import csv,pefile,struct,re,sys
pe=pefile.PE(ROOT+'/orig/LEGOBatman.exe');img=pe.get_memory_mapped_image()
done={}
for r in csv.DictReader(open(ROOT+'/config/symbols.csv')):
    if r['size'] and r['address']: done[int(r['address'],16)]=r['symbol'].rpartition(':')[2].lstrip('?_').split('@')[0]
macnames=set()
for l in open(ROOT+'/tools/symbols/mac-1.0.1.nm'):
    p=l.split()
    if len(p)==3:
        m=re.match(r'__Z\d+(\w+?)P7AISYS',p[2]) or re.match(r'_(\w+)$',p[2])
        if m: macnames.add(m.group(1))
pref=sys.argv[1]
for l in open('/tmp/kwmap.txt'):
    a,n,s,st,tab=l.split()
    if tab!=sys.argv[2]: continue
    va=int(a,16)
    if img[va-0x400000]==0xe9:
        va=va+5+struct.unpack('<i',img[va-0x400000+1:va-0x400000+5])[0]
    name=pref+s
    print(f'{va:08x} {name} {"MAC" if name in macnames else "-"} {done.get(va,"todo")}')
