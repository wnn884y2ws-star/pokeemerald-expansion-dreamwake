"""Cut the 2x3 key item sheet into 24x24, 16-colour GBA item icons.
Usage (from the repo root): python3 cut_item_icons.py key-item-sheet.jpeg
Order: Dream Pearl, Dawn Ember, Gnomon Shard / Sundial Key, Lucid Lens, Waking Bell."""
import sys
from PIL import Image

NAMES = ['dream_pearl', 'dawn_ember', 'gnomon_shard', 'sundial_key', 'lucid_lens', 'waking_bell']
TRANSPARENT = (152, 208, 160)

def is_bg(p, thr=232):
    return p[0] > thr and p[1] > thr and p[2] > thr

sheet = Image.open(sys.argv[1]).convert('RGB')
W, H = sheet.size
preview = Image.new('RGB', (6 * 30, 30), (255, 255, 255))
for idx, name in enumerate(NAMES):
    cx, cy = idx % 3, idx // 3
    cell = sheet.crop((cx * W // 3, cy * H // 2, (cx + 1) * W // 3, (cy + 1) * H // 2))
    px = cell.load()
    xs, ys = [], []
    for y in range(cell.height):
        for x in range(cell.width):
            if not is_bg(px[x, y]):
                xs.append(x); ys.append(y)
    l, t, r, b = min(xs), min(ys), max(xs) + 1, max(ys) + 1
    side = max(r - l, b - t) + 8
    mx, my = (l + r) // 2, (t + b) // 2
    box = (mx - side // 2, my - side // 2, mx - side // 2 + side, my - side // 2 + side)
    obj = cell.crop(box)
    # mask: background-coloured pixels become transparent
    # flood-fill the background from the edges so white highlights inside items stay
    mask = Image.new('L', obj.size, 255)
    op, mp = obj.load(), mask.load()
    w, h = obj.size
    stack = [(x, y) for x in range(w) for y in (0, h - 1)] + [(x, y) for y in range(h) for x in (0, w - 1)]
    while stack:
        x, y = stack.pop()
        if 0 <= x < w and 0 <= y < h and mp[x, y] and is_bg(op[x, y], 215):
            mp[x, y] = 0
            stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    small = obj.resize((24, 24), Image.LANCZOS)
    smask = mask.resize((24, 24), Image.LANCZOS).point(lambda v: 255 if v >= 110 else 0)
    q = small.quantize(colors=15, method=Image.Quantize.MEDIANCUT)
    pal = q.getpalette()[:45]
    out = Image.new('P', (24, 24), 0)
    out.putpalette(list(TRANSPARENT) + pal + [0] * (768 - 48))
    qp, sp, o = q.load(), smask.load(), out.load()
    for y in range(24):
        for x in range(24):
            if sp[x, y]:
                o[x, y] = qp[x, y] + 1
    out.save('graphics/items/icons/%s.png' % name)
    cols = [tuple(TRANSPARENT)] + [tuple(pal[i:i + 3]) for i in range(0, 45, 3)]
    with open('graphics/items/icon_palettes/%s.pal' % name, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for c in cols:
            f.write('%d %d %d\n' % c)
    preview.paste(out.convert('RGB').resize((24, 24)), (idx * 30 + 3, 3))
preview.resize((6 * 30 * 4, 30 * 4), Image.NEAREST).save('/mnt/project-files/story-items/item-icons-preview.png')
print('ok')
