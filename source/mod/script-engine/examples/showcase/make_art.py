# Pictures for the showcase (32-bit TGA, like the game's own). python make_art.py -> gui/showcase/*.tga
import os, struct
from PIL import Image, ImageDraw, ImageFont, ImageFilter
here = os.path.dirname(os.path.abspath(__file__))
out = os.path.join(here, 'gui', 'showcase')
os.makedirs(out, exist_ok=True)

def save_tga(img, name):
    img = img.convert('RGBA'); w, h = img.size; px = img.load()
    data = bytearray(struct.pack('<BBBHHBHHHHBB', 0, 0, 2, 0, 0, 0, 0, 0, w, h, 32, 0x08))
    for y in range(h - 1, -1, -1):
        for x in range(w):
            r, g, b, a = px[x, y]; data += bytes((b, g, r, a))
    open(os.path.join(out, name), 'wb').write(data)

def font(size):
    for n in ('arialbd.ttf', 'arial.ttf', 'segoeuib.ttf'):
        try: return ImageFont.truetype(n, size)
        except OSError: pass
    return ImageFont.load_default()

# background: dark vertical gradient with a faint diagonal pattern
bg = Image.new('RGBA', (800, 600))
d = ImageDraw.Draw(bg)
for y in range(600):
    t = y / 599
    d.line([(0, y), (800, y)], fill=(int(40 + 40 * t), int(14 + 10 * t), int(30 + 30 * (1 - t)), 255))
# soft vignette: darker towards the corners
vig = Image.new('L', (800, 600), 0)
vd = ImageDraw.Draw(vig)
vd.ellipse((-150, -120, 950, 720), fill=255)
vig = vig.filter(ImageFilter.GaussianBlur(120))
dark = Image.new('RGBA', (800, 600), (0, 0, 0, 255))
bg = Image.composite(bg, dark, vig)
save_tga(bg, 'bg.tga')

# "PRESS ANY KEY" with an outline
txt = 'PRESS ANY KEY'
f = font(40)
im = Image.new('RGBA', (380, 64), (0, 0, 0, 0))
d = ImageDraw.Draw(im)
w = d.textlength(txt, font=f)
pos = ((380 - w) / 2, 6)
for dx in (-3, -2, 0, 2, 3):
    for dy in (-3, -2, 0, 2, 3):
        d.text((pos[0] + dx, pos[1] + dy), txt, font=f, fill=(0, 0, 0, 255))
d.text(pos, txt, font=f, fill=(255, 226, 90, 255))
save_tga(im, 'press.tga')
print('ok')
