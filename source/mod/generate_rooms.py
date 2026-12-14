"""Generate navigation edges from the inspected, extracted level XML (no game writes)."""
from pathlib import Path
import re, json
import xml.etree.ElementTree as ET
root=Path(__file__).resolve().parent
rows=[]
for path in sorted((root.parent/'analysis/gamedata').glob('*/level.xml')):
    text=path.read_bytes().decode('latin1')
    text=re.sub(r'<\?xml.*?\?>','',text)
    level=ET.fromstring(text)
    for room in level.findall('room'):
        for edge in room.findall('neighbor'):
            rows.append((path.parent.name,room.get('name'),edge.get('name')))
def lit(s):return 'L'+json.dumps(s)
content='// Generated from gamedata.bnd level.xml. Rebuild with generate_rooms.py.\n'
content+='struct Edge { const wchar_t *level, *from, *to; };\nstatic const Edge edges[]={\n'
content+=''.join('    {'+','.join(map(lit,row))+'},\n' for row in rows)+'};\n'
(root/'rooms.h').write_text(content,encoding='utf-8')
print(f'{len(rows)} authored room edges in {len(set(r[0] for r in rows))} levels')
