"""Generate the PDF and embedded manual from docs/Manual.md. See DEVELOPMENT.md."""
from reportlab.pdfgen import canvas
from reportlab.pdfbase import pdfmetrics as fm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor
from reportlab.lib.utils import simpleSplit
import math
from pathlib import Path
import os
from reportlab.lib.utils import ImageReader
from PIL import Image
os.chdir(Path(__file__).resolve().parents[1])
version = Path('src/Version.h').read_text().split('"')[1]
pages = []
for section in Path('docs/Manual.md').read_text().strip().split('\n# '):
    intro, *blocks = section.split('\n## ')
    title, subtitle = intro.strip().lstrip('# ').splitlines()
    pages.append((title, subtitle, [part.strip().split('\n', 1) for part in blocks]))
badge = ImageReader(Image.open('branding/BeeHappy.webp').convert('RGB'))
txt = f'The Hive Launcher\nBee Happy Software   /   Version {version}   /   Haiku OS\n'
for i, (title, sub, parts) in enumerate(pages):
    txt += f'\n{i + 1} | {title}\n{sub}\n'
    for head, body in parts:
        txt += f'\n{head}\n{body}\n'
open('src/Manual.h', 'w').write('#pragma once\nstatic constexpr char kManualText[] = R"HIVE(' + txt + ')HIVE";\n')
for f, s in [('R', ''), ('B', '-Bold')]:
    fm.registerFont(TTFont(f, str(Path(os.getenv('HIVE_FONTS', '/usr/share/fonts/truetype/dejavu')) / ('DejaVuSans' + s + '.ttf'))))
c = canvas.Canvas('TheHiveLauncher-Manual.pdf', pagesize=(595, 842))
c.setTitle('The Hive Launcher • User manual • ' + version + '')
c.setAuthor('Bee Happy Software')
ink = '#182936'
honey = '#FFBD32'
teal = '#066764'

def colour(col):
    c.setFillColor(HexColor(col))

def label(x, y, s, z=11, f='R', col=ink):
    colour(col)
    c.setFont(f, z)
    c.drawString(x, y, s)

def poly(pts, col):
    p = c.beginPath()
    p.moveTo(*pts[0])
    for pt in pts[1:]:
        p.lineTo(*pt)
    p.close()
    colour(col)
    c.drawPath(p, stroke=0, fill=1)

def tile(x, y, r, col, mode=0):
    pts = [(x + r * math.cos(math.radians(i * 60 - 30)), y - r * math.sin(math.radians(i * 60 - 30))) for i in range(6)]
    poly(pts, col)
    if mode:
        inset = [3] * 6 if mode == 1 else [0.75, 0.95, 3.2, 4.8, 4.3, 1.6]
        front = [(x + (a - x) * (1 - d / r), y + (b - y) * (1 - d / r)) for (a, b), d in zip(pts, inset)]
        for i, amt in enumerate([-24, -42, -28, 29, 64, 36] if mode == 1 else [-24, -48, -38, -10, 29, 47]):
            j = (i + 1) % 6

            def tone(v):
                return min(255, max(0, v + amt if mode == 1 else v + int((v if amt < 0 else 255 - v) * amt / 100)))
            poly([pts[i], pts[j], front[j], front[i]], '#' + ''.join(('%02x' % tone(int(col[k:k + 2], 16)) for k in (1, 3, 5))))
for i, (title, sub, parts) in enumerate(pages):
    colour('#FFFDF7')
    c.rect(0, 0, 595, 842, fill=1, stroke=0)
    c.saveState()
    clip = c.beginPath()
    clip.circle(67, 797, 24.8)
    c.clipPath(clip, stroke=0)
    c.drawImage(badge, 35, 765, 64, 64)
    c.restoreState()
    label(110, 793, 'BEE HAPPY SOFTWARE', 10, 'B')
    label(402, 793, 'USER MANUAL   /   ' + version + '', 10, 'B', teal)
    label(44, 728, title, 34, 'B')
    label(46, 698, sub, 14, 'R', teal)
    colour('#F4EFDF')
    c.roundRect(44, 562, 507, 111, 12, fill=1, stroke=0)
    if i == 0:
        for j in range(7):
            a = j * math.pi / 3
            tile(124 + (31 * math.cos(a) if j else 0), 617 + (31 * math.sin(a) if j else 0), 16.7, [honey, ink, teal, ink, teal, ink, teal][j])
        label(117, 612, '+', 14, 'B')
        label(204, 630, 'Click + to add a shortcut.', 15, 'B')
        label(204, 605, 'Drag a tile to rearrange it.', 12)
        label(204, 586, 'Right-click for more options.', 12)
    elif i == 1:
        tile(297, 618, 23, honey)
        for j, word in enumerate(['Right', 'Upper right', 'Upper left', 'Left', 'Lower left', 'Lower right']):
            a = j * math.pi / 3
            x = 297 + math.cos(a) * 133
            y = 614 + math.sin(a) * 40
            label(x - fm.stringWidth(word, 'B', 11) / 2, y, word, 11, 'B')
            c.setStrokeColor(HexColor(teal))
            c.line(297 + math.cos(a) * 27, 618 + math.sin(a) * 27, 297 + math.cos(a) * (39 if j % 3 else 96), 618 + math.sin(a) * 39)
    elif i == 2:
        for j, name in enumerate(['2D flat', '3D raised', '3D Haiku perspective']):
            x = 129 + 167 * j
            tile(x, 631, 31, '#397681', j)
            label(x - fm.stringWidth(name, 'B', 10) / 2, 578, name, 10, 'B')
    elif i == 4:
        label(66, 636, 'make', 13, 'B', teal)
        label(66, 610, 'make test', 13, 'B', teal)
        label(66, 584, 'make hpkg', 13, 'B', teal)
        for k, t in enumerate(['Build the application', 'Run the portable checks', 'Create the package in dist/']):
            label(219, 636 - 26 * k, t, 12)
    else:
        colour(ink)
        c.roundRect(69, 581, 112, 73, 5, fill=1, stroke=0)
        for j in range(3):
            tile(100 + j * 24, 618, 13, honey)
        colour(honey)
        c.rect(171, 581, 10, 10, fill=1, stroke=0)
        label(206, 629, 'Look for the small handle', 15, 'B')
        label(206, 606, 'Use the lower-right corner to move', 12)
        label(206, 587, 'the entire hive instead of one shortcut.', 12)
    y = 530
    for j, (head, body) in enumerate(parts):
        label(45, y, '%02d' % (j + 1), 11, 'B', teal)
        label(79, y, head, 14, 'B')
        y -= 21
        for line in simpleSplit(body, 'R', 11, 464):
            label(79, y, line, 11)
            y -= 16
        y -= 18
    assert y > 50, 'Page overflow'
    c.setStrokeColor(HexColor('#D2CBB9'))
    c.line(44, 55, 551, 55)
    label(45, 32, 'The Hive Launcher    /    Haiku OS', 9, 'B')
    label(510, 32, f'{i + 1}  /  {len(pages)}', 9, 'B', teal)
    c.showPage()
c.save()
