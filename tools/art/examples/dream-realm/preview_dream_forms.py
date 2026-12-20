#!/usr/bin/env python3
"""Renders normal vs Dream form front sprites side by side. Run from the repo root."""
import sys
from PIL import Image, ImageDraw
names = ["slakoth","vigoroth","slaking","whismur","loudred","exploud","baltoy","claydol","chingling","chimecho","munchlax","snorlax"]
def pal(path):
    lines = open(path).read().split()
    vals = [int(x) for x in lines[3:3+48]]
    return vals + [0]*(768-len(vals))
cell = 72
out = Image.new("RGB", (cell*3, cell*len(names)), (255,255,255))
for row, n in enumerate(names):
    src = Image.open("graphics/pokemon/%s/anim_front.png" % n)
    frame = src.crop((0,0,64,64))
    for col, p in enumerate(["graphics/pokemon/%s/normal.pal" % n, "graphics/pokemon/%s/dream/normal.pal" % n, "graphics/pokemon/%s/dream/shiny.pal" % n]):
        f = frame.copy(); f.putpalette(pal(p))
        rgba = f.convert("RGBA")
        px = rgba.load(); bg = tuple(pal(p)[:3])
        for y in range(64):
            for x in range(64):
                if f.getpixel((x,y)) == 0: px[x,y] = (255,255,255,255)
        out.paste(rgba, (col*cell+4, row*cell+4))
out = out.resize((out.width*2, out.height*2), Image.NEAREST)
out.save(sys.argv[1])
