# makes font.h (16 x 32 pixel letters) for the ticket screen from DejaVu Sans Mono Bold
from PIL import Image, ImageDraw, ImageFont
f = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf', 25)
with open('font.h', 'w') as o:
    o.write('static const unsigned short font[95][32] = {\n')
    for c in range(32, 127):
        im = Image.new('L', (16, 32)); ImageDraw.Draw(im).text((0, 1), chr(c), 255, font=f)
        rows = [sum(1 << (15 - x) for x in range(16) if im.getpixel((x, y)) > 110) for y in range(32)]
        o.write('{' + ','.join(map(str, rows)) + '},\n')
    o.write('};\n')
