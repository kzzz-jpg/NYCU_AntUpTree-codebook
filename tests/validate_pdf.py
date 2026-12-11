"""Run with PyMuPDF and Pillow installed; renders every page for review."""
from pathlib import Path
import re
import pymupdf as fitz
from PIL import Image, ImageOps
root = Path(__file__).resolve().parents[1]
doc = fitz.open(root / 'codebook.pdf')
assert len(doc) == 25
thumbs = []
links = 0
for i, page in enumerate(doc):
    assert abs(page.rect.width - 595.28) < .1
    assert abs(page.rect.height - 841.89) < .1
    text = page.get_text()
    assert 'NYCU_AntUpTree' in text, (i + 1, 'header')
    assert str(i + 1) in page.get_text(clip=fitz.Rect(380, 0, 596, 42)), (i + 1, 'page number top-right')
    for link in page.get_links():
        assert link['kind'] in (fitz.LINK_GOTO, fitz.LINK_NAMED)
        assert 0 <= link['page'] < 25
        links += 1
    for block in page.get_text('dict')['blocks']:
        if 'lines' not in block:
            continue
        for line in block['lines']:
            for span in line['spans']:
                r = fitz.Rect(span['bbox'])
                assert r.x0 >= 20 and r.x1 <= 576 and r.y0 >= 0 and r.y1 <= 841.9, (i + 1, span)
    pix = page.get_pixmap(matrix=fitz.Matrix(0.65, 0.65))
    im = Image.frombytes('RGB', (pix.width, pix.height), pix.samples)
    thumbs.append(ImageOps.expand(im, border=5, fill='#aaaaaa'))
    if 19 <= i + 1 <= 25:
        page.get_pixmap(matrix=fitz.Matrix(1.5, 1.5)).save(f'/tmp/ant-codebook-page-{i+1}.png')
    print(f'page {i+1}: A4 / header / footer / text bounds / render PASS')
assert links == len(doc.get_toc()) and links > 50
names = ['基礎計算幾何', '三角剖分', '凸包', '動態凸包', '旋轉卡尺', '半平面交', '旋轉掃描線', '數位 DP', 'SOS DP', 'KMP', 'Z 演算法', 'Aho–Corasick 自動機', '後綴陣列與 LCP']
toc = doc.get_toc()
for name in names:
    entries = [x for x in toc if x[1].endswith(name)]
    assert entries, name
    for level, title, page_no in entries:
        assert name.replace(' ', '') in doc[page_no-1].get_text().replace(' ', ''), (name, page_no)
print(f'{links} internal links and geometry, DP, and string bookmarks/destinations PASS')
grid_pages = []
for i in range(25):
    page = doc[i]
    paths = page.get_drawings()
    grid = [p for p in paths if len(p['items']) > 30]
    if not grid:
        continue
    assert len(grid) == 1, (i+1, 'grid')
    grid_pages.append(i+1)
    xs, ys = set(), set()
    for kind, a, b, *rest in grid[0]['items']:
        if kind != 'l':
            continue
        if abs(a.x - b.x) < .01:
            xs.add(round(a.x, 3))
        if abs(a.y - b.y) < .01:
            ys.add(round(a.y, 3))
    for coords in (sorted(xs), sorted(ys)):
        assert len(coords) >= 19
        assert all(abs(b-a-72/2.54) < .02 for a,b in zip(coords, coords[1:]))
    print(f'page {i+1}: 1 cm grid PASS')
assert grid_pages and grid_pages == list(range(grid_pages[0],26))
print(f'Grid pages: {grid_pages}')
for start in (0, 10, 20):
    group=thumbs[start:start+10]
    w,h=group[0].size
    out=Image.new('RGB',(w*5,h*2),'white')
    for j,im in enumerate(group):
        out.paste(im,((j%5)*w,(j//5)*h))
    out.save(f'/tmp/ant-codebook-contact-{start+1}.png')
log=(root/'codebook.log').read_text()
assert not re.search(r'Overfull|Missing character|LaTeX Warning|Package .* Warning',log)
print('No overfull boxes, missing characters or LaTeX warnings PASS')
print('PDF ALL PASS')
