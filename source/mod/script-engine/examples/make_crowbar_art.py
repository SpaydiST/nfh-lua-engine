# Makes gui/crowbar/*.tga (what dialogs/crowbar.xml uses) from the sprites in gui/crowbar_src/.
import os, struct
from PIL import Image
here = os.path.dirname(os.path.abspath(__file__))
src, out = os.path.join(here, 'gui', 'crowbar_src'), os.path.join(here, 'gui', 'crowbar')
os.makedirs(out, exist_ok=True)
def save(img, name):
    img = img.convert('RGBA'); w, h = img.size
    px = img.load(); rows = []
    for y in range(h - 1, -1, -1):
        r = bytearray()
        for x in range(w):
            R, G, B, A = px[x, y]; r += bytes((B, G, R, A))
        rows.append(bytes(r))
    open(os.path.join(out, name), 'wb').write(struct.pack('<BBBHHBHHHHBB', 0, 0, 2, 0, 0, 0, 0, 0, w, h, 32, 8) + b''.join(rows))
op = lambda n: Image.open(os.path.join(src, n)).convert('RGBA')
field, target, cursor = op('314_dexterity_q_field.png'), op('319_dexterity_q_crowbar_white.png'), op('318_dexterity_q_crowbar_cursor.png')
green, red = op('350_dexterity_q_progress_front.png'), op('315_dexterity_q_field_alarm.png')
save(field, 'field.tga'); save(target, 'target.tga'); save(cursor, 'cursor.tga')
save(green, 'green.tga'); save(red, 'red.tga')   # one picture each; the script crops them (menu.crop reveal)
