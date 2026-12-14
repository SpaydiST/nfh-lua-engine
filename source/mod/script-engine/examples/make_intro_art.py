# Placeholder pictures for the intro example (replace them with your own art).
# Writes 32-bit TGA (uncompressed, bottom-up, 8 alpha bits) like the game's own logo.
# Usage: python make_intro_art.py  -> examples/gui/intro/*.tga
import math, os, struct
from PIL import Image, ImageDraw, ImageFont

here = os.path.dirname(os.path.abspath(__file__))
out = os.path.join(here, 'gui', 'intro')
os.makedirs(out, exist_ok=True)

def save_tga(img, name):
    img = img.convert('RGBA')
    w, h = img.size
    header = struct.pack('<BBBHHBHHHHBB', 0, 0, 2, 0, 0, 0, 0, 0, w, h, 32, 0x08)
    rows = []
    px = img.load()
    for y in range(h - 1, -1, -1):
        row = bytearray()
        for x in range(w):
            r, g, b, a = px[x, y]
            row += bytes((b, g, r, a))
        rows.append(bytes(row))
    with open(os.path.join(out, name), 'wb') as f:
        f.write(header + b''.join(rows))

def font(size, bold=False):
    for name in (('consolab.ttf' if bold else 'consola.ttf'), 'cour.ttf', 'arial.ttf'):
        try: return ImageFont.truetype(name, size)
        except OSError: pass
    return ImageFont.load_default()

# black screen (also the screen fade page)
save_tga(Image.new('RGBA', (800, 600), (0, 0, 0, 255)), 'black.tga')

# grey checkerboard background
img = Image.new('RGBA', (800, 600))
d = ImageDraw.Draw(img)
for y in range(0, 600, 20):
    for x in range(0, 800, 20):
        c = (104, 104, 104, 255) if (x // 20 + y // 20) % 2 == 0 else (128, 128, 128, 255)
        d.rectangle([x, y, x + 19, y + 19], fill=c)
save_tga(img, 'checker.tga')

def text_image(text, size, color=(255, 255, 255, 255), bold=False, pad=4):
    f = font(size, bold)
    box = ImageDraw.Draw(Image.new('RGBA', (1, 1))).textbbox((0, 0), text, font=f)
    w, h = box[2] - box[0] + pad * 2, box[3] - box[1] + pad * 2
    img = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    ImageDraw.Draw(img).text((pad - box[0], pad - box[1]), text, font=f, fill=color)
    return img

save_tga(text_image('pls press ENTER', 18), 'press_enter.tga')
save_tga(text_image('TEAM NAME', 44, (225, 225, 225, 255)), 'team.tga')
save_tga(text_image('Version 1.00 (Build #0000)', 12, (230, 230, 230, 255)), 'version.tga')

# hand-drawn looking ring, 8 frames: the line wobbles a little
for k in range(8):
    img = Image.new('RGBA', (48, 48), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    pts = []
    for i in range(0, 380, 10):
        a = math.radians(i)
        r = 16 + 1.6 * math.sin(3 * a + k * 0.8) + 0.8 * math.sin(7 * a - k)
        pts.append((24 + r * math.cos(a) * 1.08, 24 + r * math.sin(a) * 0.92))
    d.line(pts, fill=(255, 255, 255, 255), width=3, joint='curve')
    save_tga(img, 'ring%d.tga' % (k + 1))
print('written to', out)
