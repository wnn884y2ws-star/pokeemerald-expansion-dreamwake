import sys, os
from PIL import Image
OUT = sys.argv[1]
def rp(p):
    v=list(map(int,open(p).read().split()[3:51])); return [tuple(v[i:i+3]) for i in range(0,48,3)]
names=['aidling','blazecross','turtflare']
W=Image.new('RGB',(64*5*3+40,64*3*3+20),(255,255,255))
for r,n in enumerate(names):
    d=os.path.join(OUT,n)
    f=Image.open(d+'/anim_front.png').crop((0,0,64,64)); b=Image.open(d+'/back.png'); ic=Image.open(d+'/icon.png').crop((0,0,32,32))
    for j,(im,pal) in enumerate([(f,'normal'),(b,'normal'),(f,'shiny'),(b,'shiny')]):
        im=im.copy(); p=rp(d+'/%s.pal'%pal); im.putpalette([x for c in p for x in c]+[0]*(768-48))
        im=im.convert('RGB').resize((192,192),Image.NEAREST); W.paste(im,(j*200,r*200))
    W.paste(ic.convert('RGB').resize((96,96),Image.NEAREST),(4*200,r*200+48))
W.save(sys.argv[2])
