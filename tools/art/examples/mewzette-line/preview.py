import sys, os
from PIL import Image
OUT = sys.argv[1]; names = sys.argv[2:-1]; dst = sys.argv[-1]
def rp(p):
    v=list(map(int,open(p).read().split()[3:51])); return [tuple(v[i:i+3]) for i in range(0,48,3)]
rows=[]
for n in names:
    d=os.path.join(OUT,n); ims=[]
    for pal in ('normal.pal','shiny.pal'):
        cols=rp(os.path.join(d,pal)); flat=[x for c in cols for x in c]+[0]*720
        for f,crop in (('anim_front.png',(0,0,64,64)),('back.png',(0,0,64,64))):
            im=Image.open(os.path.join(d,f)).crop(crop); im.putpalette(flat); ims.append(im.convert('RGB'))
    ic=Image.open(os.path.join(d,'icon.png')).crop((0,0,32,32)).convert('RGB'); ims.append(ic)
    rows.append(ims)
W=sum(i.width for i in rows[0])+10*len(rows[0]); H=74*len(rows)
can=Image.new('RGB',(W,H),(255,255,255)); y=0
for r in rows:
    x=0
    for im in r: can.paste(im,(x,y)); x+=im.width+10
    y+=74
can.resize((W*3,H*3),Image.NEAREST).save(dst)
