import struct, plistlib, os, io, shutil
import numpy as np, pymupdf
from PIL import Image, ImageFilter, ImageDraw
OUT='/tmp/CatalinaCursors'; shutil.rmtree(OUT,ignore_errors=True); os.makedirs(OUT+'/cursors')
SIZES=[32,48,64,96,128]
asset=open('/tmp/cursrc/CursorAsset','rb').read(); BASE=7548928
def q(o): return struct.unpack_from('<Q',asset,o)[0]
def dbl(o): return struct.unpack_from('<d',asset,o)[0]
def system(va):
    o=BASE+va-0x733000
    w,h,hx,hy=dbl(o),dbl(o+8),dbl(o+16),dbl(o+24); frames,dur,nrep=q(o+32),struct.unpack_from('<f',asset,o+40)[0],q(o+48)
    reps=[]
    for i in range(nrep):
        p=q(o+56+8*i); rw,rh=q(p),q(p+8)
        fr=[]
        for f in range(frames):
            a=np.frombuffer(asset,np.uint8,rw*rh*4,p+32+f*rw*rh*4).reshape(rh,rw,4)[:,:,[2,1,0,3]]
            fr.append(Image.frombuffer('RGBa',(rw,rh),a.tobytes(),'raw','RGBa',0,1))
        reps.append(fr)
    return w,h,hx,hy,frames,dur,reps
ids={}
o=BASE
for i in range(9): ids[q(o+16*i)]=q(o+16*i+8)

def from_system(cid):
    w,h,hx,hy,frames,dur,reps=system(ids[cid])
    best=reps[-1]
    def at(k,f):   # k = pixels per point; premultiplied
        src=next((r for r in reps if r[0].width>=round(w*k)),best)
        return src[f].resize((round(w*k),round(h*k)),Image.LANCZOS)
    return dict(w=w,h=h,hot=(hx,hy),frames=frames,dur=dur or 0,at=at)

def from_hi(name):
    d='/tmp/cursrc/hi/'+name
    p=plistlib.load(open(d+'/info.plist','rb'))
    page=pymupdf.open(d+'/cursor.pdf')[0]
    M=4   # room for the shadow around the PDF page
    n=p.get('frames',1); w=page.rect.width; h=page.rect.height/n
    def at(k,f):
        S=4
        pix=page.get_pixmap(matrix=pymupdf.Matrix(k*S,k*S),clip=pymupdf.Rect(0,h*f,w,h*(f+1)),alpha=True)
        im=Image.frombytes('RGBA',(pix.width,pix.height),pix.samples)
        im=Image.frombytes('RGBa',im.size,im.tobytes())     # MuPDF samples are premultiplied
        im=im.resize((round(w*k),round(h*k)),Image.LANCZOS).convert('RGBA')
        roomy=Image.new('RGBA',(round((w+2*M)*k),round((h+2*M)*k)),(0,0,0,0))
        roomy.paste(im,(round(M*k),round(M*k))); im=roomy
        if 'shadowcolor' in p:
            r,g,b,a=p['shadowcolor']
            pad=Image.new('L',im.size,0)
            pad.paste(im.split()[3].point(lambda v:int(v*a)),(round(p.get('shadowoffsetx',0)*k),round(-p.get('shadowoffsety',0)*k)))
            sh=Image.new('RGBA',im.size,(int(r*255),int(g*255),int(b*255),0))
            sh.putalpha(pad.filter(ImageFilter.GaussianBlur(p.get('blur',1)*k/2)))
            sh.alpha_composite(im); im=sh
        return im.convert('RGBa')
    return dict(w=w+2*M,h=h+2*M,hot=(p.get('hotx',0)+M,p.get('hoty',0)+M),frames=n,dur=p.get('delay',0),at=at)

def layout(c):
    # fit everything that is visible into the 32 pt Windows cursor square
    k=8; box=None
    for f in range(c['frames']):
        b=c['at'](k,f).convert('RGBA').split()[3].point(lambda v:255 if v>8 else 0).getbbox()
        if b: box=b if not box else (min(box[0],b[0]),min(box[1],b[1]),max(box[2],b[2]),max(box[3],b[3]))
    x0,y0,x1,y1=[v/k for v in box]
    fit=min(1,32/max(x1-x0,y1-y0))
    hx,hy=c['hot']
    # keep the picture's own origin when it already fits, otherwise move it
    ox=0 if x0>=0 and x1<=32 else x0; oy=0 if y0>=0 and y1<=32 else y0
    if fit<1: ox,oy=x0,y0
    return ox,oy,fit

def image(c,size,f,lay):
    ox,oy,fit=lay; k=size/32*fit
    src=c['at'](k,f)
    can=Image.new('RGBa',(size,size),(0,0,0,0))
    can.paste(src,(round(-ox*k),round(-oy*k)))
    hot=(max(0,min(size-1,round((c['hot'][0]-ox)*k))),max(0,min(size-1,round((c['hot'][1]-oy)*k))))
    return can.convert('RGBA'),hot

def cur_bytes(imgs):
    head=struct.pack('<HHH',0,2,len(imgs)); dirs=b''; blobs=b''
    off=6+16*len(imgs)
    for im,(hx,hy) in imgs:
        s=im.width
        bgra=np.array(im)[::-1,:,[2,1,0,3]].tobytes()
        mask=b'\0'*(((s+31)//32)*4*s)
        blob=struct.pack('<IiiHHIIiiII',40,s,s*2,1,32,0,len(bgra)+len(mask),0,0,0,0)+bgra+mask
        dirs+=struct.pack('<BBBBHHII',s%256,s%256,0,0,hx,hy,len(blob),off)
        off+=len(blob); blobs+=blob
    return head+dirs+blobs

def chunk(tag,data): return tag+struct.pack('<I',len(data))+data+(b'\0' if len(data)&1 else b'')

def write(name,c):
    lay=layout(c)
    if c['frames']==1:
        open(f'{OUT}/cursors/{name}.cur','wb').write(cur_bytes([image(c,s,0,lay) for s in SIZES])); ext='cur'
    else:
        rate=max(1,round(c['dur']*60))
        frames=b''.join(chunk(b'icon',cur_bytes([image(c,s,f,lay) for s in (32,48,64,96)])) for f in range(c['frames']))
        anih=struct.pack('<9I',36,c['frames'],c['frames'],0,0,0,0,rate,1)
        body=b'ACON'+chunk(b'anih',anih)+chunk(b'LIST',b'fram'+frames)
        open(f'{OUT}/cursors/{name}.ani','wb').write(chunk(b'RIFF',body)); ext='ani'
    previews.append((name,image(c,128,0,lay)[0]))
    return f'{name}.{ext}'

previews=[]; files={}
for name,cid in (('arrow',0),('ibeam',1),('wait',7)): files[name]=write(name,from_system(cid))
for name in sorted(os.listdir('/tmp/cursrc/hi')): files[name]=write(name,from_hi(name))
cols=8; rows=(len(previews)+cols-1)//cols
sheet=Image.new('RGBA',(cols*170,rows*170),(200,200,200,255)); d=ImageDraw.Draw(sheet)
for i,(n,im) in enumerate(previews):
    x,y=i%cols*170,i//cols*170
    sheet.alpha_composite(im,(x+21,y+10)); d.text((x+85,y+150),n[:22],fill=(0,0,0,255),anchor='mm',font_size=13)
sheet.save(OUT+'/preview.png')
print(len(files))

# Windows roles, in the order of the registry scheme
roles=[('Arrow','arrow'),('Help','help'),('AppStarting','busybutclickable'),('Wait','wait'),('Crosshair','cross'),('IBeam','ibeam'),
       ('NWPen',None),('No','notallowed'),('SizeNS','resizenorthsouth'),('SizeWE','resizeeastwest'),('SizeNWSE','resizenorthwestsoutheast'),
       ('SizeNESW','resizenortheastsouthwest'),('SizeAll','move'),('UpArrow',None),('Hand','pointinghand')]
rows=',\n'.join("  %s = '%s'"%(r,files[n]) for r,n in roles if n).replace(',\n','\n')
ps='''param([switch]$Restore)
$key = 'HKCU:\\Control Panel\\Cursors'
$backup = Join-Path $PSScriptRoot 'backup.json'
$roles = 'Arrow','Help','AppStarting','Wait','Crosshair','IBeam','NWPen','No','SizeNS','SizeWE','SizeNWSE','SizeNESW','SizeAll','UpArrow','Hand'
$mine = @{
'''+rows+'''
}
if ($Restore) {
  if (-not (Test-Path $backup)) { Write-Host 'Нечего возвращать'; return }
  $old = Get-Content $backup -Raw -Encoding UTF8 | ConvertFrom-Json
  foreach ($p in $old.PSObject.Properties) { Set-ItemProperty $key -Name $p.Name -Value $p.Value }
} else {
  if (-not (Test-Path $backup)) {
    $old = @{}
    $item = Get-Item $key
    foreach ($r in $roles + '(default)') { $n = $r -replace '\\(default\\)',''; $old[$r] = [string]$item.GetValue($n, '', 'DoNotExpandEnvironmentNames') }
    $old | ConvertTo-Json | Set-Content $backup -Encoding UTF8
  }
  foreach ($r in $mine.Keys) { Set-ItemProperty $key -Name $r -Value (Join-Path $PSScriptRoot ('cursors\\' + $mine[$r])) }
  Set-ItemProperty $key -Name '(default)' -Value 'macOS Catalina'
}
Add-Type -Namespace W -Name U -MemberDefinition '[DllImport("user32.dll")] public static extern bool SystemParametersInfo(int a, int b, System.IntPtr c, int d);'
[void][W.U]::SystemParametersInfo(0x57, 0, [IntPtr]::Zero, 3)
Write-Host 'Готово'
'''
open(OUT+'/cursors.ps1','w',encoding='utf-8-sig',newline='\r\n').write(ps)
for fn,arg in (('Включить курсоры Mac.bat',''),('Вернуть обычные курсоры.bat',' -Restore')):
    open(OUT+'/'+fn,'w',newline='\r\n').write('@echo off\npowershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0cursors.ps1"'+arg+'\n')
