import csv
import json
import os
import re
import collections

SP = os.path.dirname(os.path.abspath(__file__))
os.chdir(SP)
OUT = r'C:\Users\belig\.codex\.chatgpt-projects\g-p-6ac9742d1ec0819199412d5d3e21c612\recreation_b84'
FN = 'dc84/functions'

G = json.load(open('global_strings84.json'))
VT = json.load(open('vt84.json'))
HAND = json.load(open('handlers84.json'))
IDX = json.load(open('dc84/decompile-index.json'))['functions']
from fn84 import func_of

# ---- modules by address -------------------------------------------------------------------
MODULES = [
    (0x401000, 0x404000, 'app', 'App_menu_userdata', 'Приложение: главное меню, файл userdata.ngh, строки интерфейса'),
    (0x404000, 0x409000, 'app', 'App_input_commands', 'Ввод, курсоры, камера, обработка команд игры (shortcuts)'),
    (0x409000, 0x40c000, 'app', 'App_options_loading', 'Загрузка strings.xml/briefing, GameOptions, экран загрузки'),
    (0x40c000, 0x40e000, 'app', 'App_progress', 'Прогресс игрока: состояния уровней (locked/playable/finished), награды'),
    (0x40e000, 0x413000, 'app', 'App_main_loop_window', 'Главный цикл, скорости, титры, окно, shortcuts (unlockall, screenshot)'),
    (0x413000, 0x417000, 'base', 'Base_errors_strings', 'Сообщения об ошибках, wstring, контейнеры'),
    (0x417000, 0x419000, 'base', 'Base_xml_writer', 'XML Writer (лог игры)'),
    (0x419000, 0x41d000, 'video', 'Video_ddraw_crash', 'DirectDraw, форматы поверхностей, отчёт о падении, информация о системе'),
    (0x41d000, 0x420000, 'base', 'Base_zlib_inflate', 'zlib: распаковка'),
    (0x420000, 0x423000, 'base', 'Base_xml_parser_log', 'XML-разбор, Call.log'),
    (0x423000, 0x42a000, 'video', 'Video_DirectDraw1Context', 'DirectDraw1Context: present*, paint server'),
    (0x42a000, 0x436000, 'base', 'Base_zlib_xml_containers', 'zlib, кодировки XML, контейнеры, изображения'),
    (0x436000, 0x43a000, 'level', 'Level_data_loading', 'Загрузка tricks.xml, level.xml, объектов'),
    (0x43a000, 0x43c000, 'level', 'Level_factory_start', 'LevelFactory::createLevel, начало и конец уровня, джинглы'),
    (0x43c000, 0x43e500, 'level', 'Level_messages_GameLogicLog', 'Сообщения GameLogicLog (*Msg -> XML)'),
    (0x43e500, 0x450b40, 'level', 'Level_core_neighbor_ai', 'Ядро Level: действия, трюки, ИИ соседа, задачи'),
    (0x472000, 0x47f000, 'level', 'Level_api_jobs', 'API уровней: задания, перемещение, объекты, звук'),
    (0x47f000, 0x481000, 'level', 'Level_helpers', 'Вспомогательные: умные указатели, строки'),
    (0x481000, 0x497000, 'crt', 'CRT_msvc_runtime', 'Runtime MSVC (start-up, malloc, printf, float)'),
    (0x497000, 0x4dc000, 'init', 'Init_static_strings', 'Статические инициализаторы глобальных строк'),
]

# ---- level units by creator -----------------------------------------------------------------
LEVELS = [  # (end address, unit name, creators in unit)
    (0x454460, 'Level_DIY', 'DIY, DIY aux'),
    (0x456f30, 'Level_Laundry', 'laundry, laundry aux'),
    (0x459060, 'Level_Art', 'art, art aux'),
    (0x45a2e0, 'Level_Tutorial3', 'tut3 HAL, tut3 neighbor'),
    (0x45b3c0, 'Level_Tutorial2', 'tut2 HAL, tut2 neighbor'),
    (0x45bbb0, 'Level_Tutorial1', 'tut1 HAL'),
    (0x45e5a0, 'Level_Suntan', 'suntan (+ соседние скрипты tutorial_1)'),
    (0x45f5d0, 'Level_Mail', 'mail'),
    (0x461700, 'Level_Barbecue', 'barbecue'),
    (0x462bb0, 'Level_Pie', 'pie'),
    (0x4651f0, 'Level_Fitness', 'fitness'),
    (0x4684c0, 'Level_Hunter', 'hunter'),
    (0x46b6e0, 'Level_Pig', 'pig'),
    (0x46c490, 'Level_Bath', 'bath'),
    (0x46f100, 'Level_Piano', 'piano'),
    (0x470600, 'Level_Sofa', 'sofa'),
    (0x4712d0, 'Level_Peep', 'peep'),
]


def module_of(a):
    for lo, hi, d, f, desc in MODULES:
        if lo <= a < hi:
            return d, f, desc
    if 0x450b40 <= a < 0x472000:
        for end, name, cr in LEVELS:
            if a <= end:
                return 'levels', name, 'Скрипты уровня; создатели: ' + cr
        return 'levels', 'Level_Peep', 'Скрипты уровня; создатели: peep'
    return 'misc', 'Misc', 'Прочее'


# ---- names ---------------------------------------------------------------------------------
names = {}
conf = {}


def setn(a, n, c, why):
    if a not in names:
        names[a] = (n, c, why)


KEYMAP = {'peep': 'Level_Peep', 'sofa': 'Level_Sofa', 'piano': 'Level_Piano', 'bath': 'Level_Bath', 'pig': 'Level_Pig',
          'laundry': 'Level_Laundry', 'hunter': 'Level_Hunter', 'fitness': 'Level_Fitness', 'pie': 'Level_Pie',
          'barbecue': 'Level_Barbecue', 'DIY': 'Level_DIY', 'art': 'Level_Art', 'mail': 'Level_Mail', 'suntan': 'Level_Suntan',
          'tut2 neighbor(2b)': 'Level_Tutorial2_Neighbor', 'tut3 neighbor': 'Level_Tutorial3_Neighbor',
          'tut1 HAL': 'Level_Tutorial1_HAL', 'tut2 HAL(2a)': 'Level_Tutorial2_HAL', 'tut3 HAL': 'Level_Tutorial3_HAL',
          'art aux': 'Level_Art_Aux', 'laundry aux': 'Level_Laundry_Aux', 'DIY aux': 'Level_DIY_Aux'}
for k, (cr, vts, slots) in VT.items():
    cls = KEYMAP.get(k, k)
    setn(int(cr, 16), 'create_' + cls, 'high', 'создатель класса из LevelFactory::createLevel')
    setn(int(slots[2], 16), cls + '::run', 'high', 'слот 2 vtable = run')

setn(0x439fe0, 'LevelFactory::createLevel', 'high', 'сравнивает имя уровня и роль (woody/neighbor/dog/chili/HAL/aux)')
setn(0x413780, 'wstring_equals', 'high', 'используется как сравнение имён поведений и объектов')
setn(0x4728d0, 'ScriptQueue::sendBehavior', 'medium', 'ставит в очередь (цель, поведение, от кого, кому)')
setn(0x476f50, 'TriggerManager::checkNoiseTriggers', 'low', 'обход таблицы триггеров, вызов 0x472120')
setn(0x4772f0, 'TriggerManager::checkObjectTriggers', 'low', 'обход таблицы триггеров')
setn(0x447b70, 'Actor::onBehavior', 'medium', 'сравнивает "startle_woody"')
setn(0x4732d0, 'Level::lookAt', 'medium', 'играет sfx/illegal.wav, если Вуди нельзя осмотреть; слова lookat, lookat_inv')
setn(0x45bfa0, 'Level_Tutorial1_Dog::run', 'low', 'шлёт startle_woody; fallasleep/sleep/wakeup/bark1/bark3')
setn(0x468c40, 'Level_Pig::run', 'low', 'шлёт wakeup, pause, resume роли chili')
for sc, why in [(0x4083c0, 'App::handleShortcut')]:
    pass
for a in (0x40855f, 0x408524, 0x4084e9, 0x409362):
    f = func_of(a)
    if f:
        setn(f, 'App::handleShortcut', 'medium', 'содержит строки fill_inventory/toggle_ui/toggle_applause/analyse')
f = func_of(0x40f9ba)
if f:
    setn(f, 'App::handleDebugKeys', 'medium', 'unlockall, screenshot')
for a in HAND:
    pass
for a, ws in HAND.items():
    setn(int(a, 16), 'onBehavior_' + a[2:], 'medium', 'сравнивает: ' + ', '.join(ws))


def msgname(text):
    m = re.search(r'L"(\w+Msg)"', text)
    return m.group(1) if m else None


# ---- read all functions -----------------------------------------------------------------------
NOISE_VARS = r'(?:ExceptionList|puStack_8|pvStack_c|local_c|local_4(?:\._\d_\d)?)'
noise_line = re.compile(r'^\s*' + NOISE_VARS + r'\s*=.*;\s*$')
noise_decl = re.compile(r'^\s*(?:void \*local_c|void \*pvStack_c|undefined1 \*puStack_8|undefined4 local_4|undefined1 local_4|undefined3 uStack_3|int local_4|uint local_4);\s*$')


def ident(s):
    i = re.sub(r'[^0-9A-Za-z]+', '_', s).strip('_')
    return ('STR_' + (i[:40] or 'x'))


str_ident = {}
for a, s in G.items():
    str_ident[int(a, 16)] = ident(s)


def clean(text):
    body = text.split('not original source\n', 1)[-1].strip('\n')
    lines = body.split('\n')
    if 'ExceptionList' in body:
        lines = [l for l in lines if not noise_line.match(l) and not noise_decl.match(l)]
    body = '\n'.join(lines)
    body = re.sub(r'\n{3,}', '\n\n', body)
    body = re.sub(r'DAT_0*([0-9a-f]{6,8})', lambda m: str_ident.get(int(m.group(1), 16), 'DAT_' + m.group(1)), body)
    return body


funcs = []
skipped = []
msgcount = collections.Counter()
for e in IDX:
    if not re.fullmatch(r'0x[0-9a-fA-F]+', e['address']):
        skipped.append(e['address'])
        continue
    a = int(e['address'], 16)
    if 'relative_path' not in e:
        skipped.append(a)
        continue
    p = os.path.join(FN, e['relative_path'].split('/')[-1])
    if not os.path.exists(p):
        skipped.append(a)
        continue
    t = open(p, encoding='utf-8', errors='ignore').read()
    size = 0
    if e['body']['available'] and e['body']['ranges']:
        size = sum(int(r['end'], 16) - int(r['start'], 16) + 1 for r in e['body']['ranges'])
    mn = msgname(t)
    if mn and a not in names and 0x43c000 <= a < 0x451000:
        msgcount[mn] += 1
        nm = 'GameLogicLog::write_' + mn + ('' if msgcount[mn] == 1 else '_%d' % msgcount[mn])
        setn(a, nm, 'high', 'пишет XML-сообщение ' + mn)
    funcs.append((a, size, t))
funcs.sort()

# Evidence-backed names for this Build 84 snapshot. Keep the table in the
# checked-in source tree so regeneration does not discard reviewed labels.
review_file = os.path.join(SP, '..', 'reviewed_symbols.csv')
if os.path.isfile(review_file):
    available = {a for a, _size, _text in funcs}
    reviewed = set()
    with open(review_file, encoding='utf-8', newline='') as fh:
        for row in csv.DictReader(fh):
            a = int(row['address'], 16)
            if a not in available or a in reviewed:
                raise ValueError(f'Unexpected or duplicate Build 84 address: {a:#x}')
            reviewed.add(a)
            names[a] = (row['name'], row['confidence'], row['evidence'])


def fname(a):
    return names[a][0] if a in names else 'FUN_%08x' % a


def rename_calls(body):
    def r(m):
        a = int(m.group(1), 16)
        return fname(a) if a in names else m.group(0)
    return re.sub(r'FUN_0*([0-9a-f]{6,8})', r, body)


groups = collections.defaultdict(list)
meta = {}
for a, size, t in funcs:
    d, f, desc = module_of(a)
    if re.search(r'\bvoid Unwind_[0-9a-f]+\(', t) or 'EXCEPTION' in t.split('not original source\n', 1)[-1][:80]:
        d, f, desc = 'crt', 'SEH_unwind_funclets', 'Заглушки очистки при исключениях (сгенерированы компилятором MSVC; вызывают деструкторы локальных объектов)'
    groups[(d, f)].append((a, size, t))
    meta[(d, f)] = desc

os.makedirs(OUT, exist_ok=True)
index_rows = []
total = 0
for (d, f), items in sorted(groups.items(), key=lambda kv: kv[1][0][0]):
    os.makedirs(os.path.join(OUT, 'src', d), exist_ok=True)
    path = os.path.join(OUT, 'src', d, f + '.cpp')
    out = []
    out.append('// %s' % meta[(d, f)])
    out.append('// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса %#x–%#x, функций: %d.' % (items[0][0], items[-1][0], len(items)))
    out.append('// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,')
    out.append('// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.')
    out.append('#include "../../include/strings.h"\n')
    for a, size, t in items:
        n = fname(a)
        extra = ''
        if a in names:
            extra = '  [%s: %s]' % (names[a][1], names[a][2])
        out.append('// ===== 0x%06x  %s  (%d байт)%s' % (a, n, size, extra))
        b = rename_calls(clean(t))
        out.append(b)
        out.append('')
        total += 1
    open(path, 'w', encoding='utf-8').write('\n'.join(out))
    index_rows.append((d, f, meta[(d, f)], len(items), '0x%06x–0x%06x' % (items[0][0], items[-1][0])))

# strings.h
os.makedirs(os.path.join(OUT, 'include'), exist_ok=True)
byid = collections.defaultdict(list)
for a, s in G.items():
    byid[(ident(s), s)].append(a)
with open(os.path.join(OUT, 'include', 'strings.h'), 'w', encoding='utf-8') as fh:
    fh.write('// Глобальные строки игры (std::wstring, создаются при запуске). Много копий одной строки в разных единицах трансляции\n')
    fh.write('// сведены к одному имени; адреса копий указаны для справки.\n')
    for (i, s), adr in sorted(byid.items(), key=lambda kv: kv[0][1]):
        fh.write('#define %s L"%s"  // %d копий, например %s\n' % (i, s.replace('\\', '\\\\').replace('"', '\\"'), len(adr), adr[0]))

# names.csv
with open(os.path.join(OUT, 'names.csv'), 'w', encoding='utf-8', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['address', 'name', 'confidence', 'evidence'])
    for a in sorted(names):
        w.writerow(['0x%06x' % a, names[a][0], names[a][1], names[a][2]])

# index.md
with open(os.path.join(OUT, 'INDEX.md'), 'w', encoding='utf-8') as fh:
    fh.write('# Neighbours from Hell, Build 84: исходники по модулям\n\n')
    fh.write('| Папка | Файл | Что внутри | Функций | Адреса |\n|---|---|---|---|---|\n')
    for d, f, desc, n, rng in index_rows:
        fh.write('| %s | `%s.cpp` | %s | %d | %s |\n' % (d, f, desc, n, rng))
    fh.write('\nВсего функций: %d. Названо вручную (по анализу): %d, остальные остаются `FUN_<адрес>`.\n' % (total, len(names)))
print(total, len(names), len(index_rows), 'skipped', len(skipped))
json.dump([a if isinstance(a, str) else hex(a) for a in skipped], open('skipped84.json', 'w'))
