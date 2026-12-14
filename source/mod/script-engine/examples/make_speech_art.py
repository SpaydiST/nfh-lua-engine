# Builds the speech bubble pictures from the user's sprites (cloud: top / center / bottom / spitz):
#   python make_speech_art.py [sprites_dir]
# Writes gui/speech/bubble_<n>.tga (n = how many times the center piece is repeated, 0..MAXN) and
# dialogs/speech_bubble_<n>.xml. Top, center, bottom are cropped to their opaque rows and stacked without
# gaps; the tail (spitz) is glued under the bottom piece. gui/speech/*.tga -> gfxdata.bnd,
# dialogs/*.xml -> modloader.bnd. The sizes printed at the end are copied into scripts/speech.lua (GEOM).
import os, struct, sys
from PIL import Image

SRC = sys.argv[1] if len(sys.argv) > 1 else r'C:\Users\belig\Documents\кдс\Export_converted\level_bath\level_bath.cap\cap\sprites_png'
NL = chr(13) + chr(10)
MAXN = 6                 # most repeats of the center piece
TAIL_OVERLAP = 28        # pixels the tail goes up into the bottom piece
TAIL_X = 72              # tail centre from the left edge of the picture (variant 'l'; the 'r' variant is mirrored)
here = os.path.dirname(os.path.abspath(__file__))
art, pages = os.path.join(here, 'gui', 'speech'), os.path.join(here, 'dialogs')
os.makedirs(art, exist_ok=True); os.makedirs(pages, exist_ok=True)

def load(n):
    im = Image.open(os.path.join(SRC, n)).convert('RGBA')
    return im.crop(im.getchannel('A').getbbox())

def seam(im, atop):
    # drop rows at the joining edge that are see-through in the middle (they would show as a gap)
    a = im.getchannel('A'); mx = im.width // 2
    ys = range(im.height) if atop else range(im.height - 1, -1, -1)
    for y in ys:
        if a.getpixel((mx, y)) == 255: break
    return im.crop((0, 0, im.width, y + 1)) if not atop else im.crop((0, y, im.width, im.height))

top, mid, bot, tail = (load(n) for n in ('276_misc_q_textbubble_top.tga', '277_misc_q_textbubble_center.tga',
                                          '275_misc_q_textbubble_bottom.tga', '278_misc_q_textbubble_spitz.tga'))
top, bot = seam(top, False), seam(bot, True)
W = max(top.width, mid.width, bot.width)

def save(img, name):
    w, h = img.size; px = img.load(); rows = []
    for y in range(h - 1, -1, -1):
        r = bytearray()
        for x in range(w):
            R, G, B, A = px[x, y]; r += bytes((B, G, R, A))
        rows.append(bytes(r))
    open(os.path.join(art, name), 'wb').write(struct.pack('<BBBHHBHHHHBB', 0, 0, 2, 0, 0, 0, 0, 0, w, h, 32, 8) + b''.join(rows))

for n in range(MAXN + 1):
    body = top.height + mid.height * n + bot.height
    img = Image.new('RGBA', (W, body + tail.height - TAIL_OVERLAP), (0, 0, 0, 0))
    img.alpha_composite(top, (0, 0))
    for i in range(n): img.alpha_composite(mid, (0, top.height + i * mid.height))
    img.alpha_composite(bot, (0, top.height + mid.height * n))
    img.alpha_composite(tail, (TAIL_X - tail.width // 2, body - TAIL_OVERLAP))
    for suffix, im in (('', img), ('r', img.transpose(Image.FLIP_LEFT_RIGHT))):
        save(im, 'bubble_%d%s.tga' % (n, suffix))
        xml = ('<?xml version="1.0"?>' + NL + NL + '<!-- Speech bubble (scripts/speech.lua), made by make_speech_art.py. -->' + NL +
               '<dialog gfx="gui/speech/bubble_%d%s.tga" offset="-3000/-3000"/>' % (n, suffix) + NL)
        open(os.path.join(pages, 'speech_bubble_%d%s.xml' % (n, suffix)), 'w', newline=NL).write(xml)
print('tail_x', TAIL_X, 'width', W, 'top', top.height, 'center', mid.height, 'bottom', bot.height, 'tail', tail.height, 'overlap', TAIL_OVERLAP)

# ---- the same cloud for the game's own scene bubble (gui/ingame/cloud_*.tga) ----
# The scene bubble stacks four pictures: top, center (repeated), bottom, spitz (tail). The native ones are
# 200 pixels wide, so the cloud is scaled to that width. The pieces stay separate: the game assembles
# them at run time (height follows the text).
SCENE_W = 200
TEXT_DOWN = 0            # extra transparent rows under the tail: the game centres the text in the whole stack, more rows = text lower
TAIL_IN_BOTTOM = True    # tail drawn into the bottom piece (the stack is centred as a whole, so the text moves down); False: separate spitz piece
S = SCENE_W / W
def scaled(im):
    return im.resize((SCENE_W, max(1, round(im.height * S))), Image.LANCZOS)
# bottom + tail drawn together, then cut in two: the last TAIL_OVERLAP rows of the cloud edge travel with the
# tail into the spitz picture, so the tail meets the cloud edge without a gap when the game stacks the pieces.
joined = Image.new('RGBA', (W, bot.height + tail.height - TAIL_OVERLAP), (0, 0, 0, 0))
joined.alpha_composite(bot, (0, 0))
joined.alpha_composite(tail, (TAIL_X - tail.width // 2, bot.height - TAIL_OVERLAP))
joined = scaled(joined)
cut = round((bot.height - TAIL_OVERLAP) * S)
bottom_s, spitz_s = joined.crop((0, 0, SCENE_W, cut)), joined.crop((0, cut, SCENE_W, joined.height))
os.makedirs(os.path.join(here, 'gui', 'ingame'), exist_ok=True)
art2 = os.path.join(here, 'gui', 'ingame')
def save2(img, name):
    global art
    keep, art = art, art2
    try: save(img, name)
    finally: art = keep
save2(scaled(top), 'cloud_top.tga'); save2(scaled(mid), 'cloud_center.tga')
if TAIL_IN_BOTTOM:
    whole = Image.new('RGBA', (SCENE_W, joined.height + TEXT_DOWN), (0, 0, 0, 0)); whole.alpha_composite(joined, (0, 0))
    bottom_s, spitz_s = whole, Image.new('RGBA', (SCENE_W, 2), (0, 0, 0, 0))
save2(bottom_s, 'cloud_bottom.tga'); save2(spitz_s, 'cloud_spitz.tga')
print('scene cloud: top', scaled(top).size, 'center', scaled(mid).size, 'bottom', bottom_s.size, 'spitz', spitz_s.size)
