# Достаёт из AppKit дизассемблер методов, отвечающих за анимацию окон, и значения констант в них
import re, struct, subprocess, sys
binary, out = sys.argv[1], sys.argv[2]
loads = subprocess.run(['otool', '-l', binary], capture_output=True, text=True).stdout
segs = [(int(a, 16), int(s, 16), int(o)) for a, s, o in re.findall(r'cmd LC_SEGMENT_64.*?vmaddr (0x\w+)\s+vmsize (0x\w+)\s+fileoff (\d+)', loads, re.S)]
data = open(binary, 'rb').read()
def at(addr, n):
    for base, size, off in segs:
        if base <= addr < base + size:
            return data[off + addr - base: off + addr - base + n]
    return b''
want = re.compile(r'WindowTransformAnimation|WindowScaleAnimation|animationBehavior|_?orderFrontAnimat|_?orderOutAnimat|OrderingAnimation|orderingAnimation|miniaturizeAnimat|zoomAnimat|animationResizeTime|_NSWindowAnimat|NSWindowAnimat|SheetEffect|SheetAnimat|_NSWindowExitFullScreen|_NSWindowEnterFullScreen', re.I)
p = subprocess.Popen(['otool', '-tV', '-p', '__text', binary] if False else ['otool', '-tV', binary], stdout=subprocess.PIPE, text=True, errors='replace')
keep, name, block, total = [], None, [], 0
def flush():
    global total
    if name and want.search(name):
        keep.append(name + ':'); keep.extend(block); total += 1
for line in p.stdout:
    line = line.rstrip('\n')
    if line.endswith(':') and not line.startswith('0000'):
        flush(); name, block = line[:-1], []
    else:
        block.append(line)
flush()
# значения по адресам, на которые ссылаются инструкции
res = []
for i, l in enumerate(keep):
    m = re.match(r'(\w{16})\t(\S+)\t(-?0x\w+|-?\d+)?\(%rip\)', l)
    if m and m.group(3) and i + 1 < len(keep) and re.match(r'\w{16}\t', keep[i + 1]):
        target = int(keep[i + 1][:16], 16) + int(m.group(3), 0)
        op = m.group(2)
        if 'sd' in op or 'pd' in op:
            raw = at(target, 8); v = struct.unpack('<d', raw)[0] if len(raw) == 8 else None
        elif 'ss' in op or 'ps' in op:
            raw = at(target, 4); v = struct.unpack('<f', raw)[0] if len(raw) == 4 else None
        elif op == 'movabsq': v = None
        else: v = None
        if v is not None: l += '    ;= %r' % v
    res.append(l)
open(out, 'w').write('\n'.join(res))
print('methods', total, 'lines', len(res))
