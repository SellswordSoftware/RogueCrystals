from pathlib import Path
from PIL import Image

root = Path(__file__).resolve().parents[1]
image = Image.open(root / 'art/victory-c-blue-mist.png')
width, height = 128, 119
pixels = image.crop((0, 0, width, height)).tobytes()
costs = [0] * (len(pixels) + 1)
choices = [None] * len(pixels)
for i in range(len(pixels) - 1, -1, -1):
    best = (6 + costs[i + 1], 'pixel', 1)
    for length in range(2, min(17, len(pixels) - i) + 1):
        if pixels[i + length - 1] != pixels[i]:
            break
        best = min(best, (10 + costs[i + length], 'run', length))
    if i >= width:
        for length in range(1, min(32, len(pixels) - i) + 1):
            if pixels[i + length - 1] != pixels[i + length - 1 - width]:
                break
            best = min(best, (6 + costs[i + length], 'copy', length))
    costs[i], kind, length = best
    choices[i] = kind, length

bits = []
def add(value, count):
    bits.extend((value >> i) & 1 for i in range(count))
i = 0
while i < len(pixels):
    kind, length = choices[i]
    if kind == 'copy':
        add(0, 1)
        add(length - 1, 5)
    else:
        add(1, 1)
        add(kind == 'run', 1)
        add(pixels[i], 4)
        if kind == 'run':
            add(length - 2, 4)
    i += length
data = [sum(value << bit for bit, value in enumerate(bits[i:i + 8])) for i in range(0, len(bits), 8)]
data.append(0) # Safe lookahead in SpriteReader.
palette = image.getpalette()
colours = [f'0x{palette[i]//17:x}{palette[i+1]//17:x}{palette[i+2]//17:x}' for i in range(0,48,3)]
(root/'VictoryArt.h').write_text('''#pragma once

// Lossless RGB444 pixels for the first 119 scanlines of victory-c-blue-mist.png.
// The remaining nine scanlines contain the ending controls.
static constexpr uint16_t VictoryPalette[] = {
    ''' + ', '.join(colours) + '''
};
static constexpr uint8_t VictoryPixels[] = {
''' + ''.join('    '+', '.join(f'0x{v:02x}' for v in data[i:i+16])+',\n' for i in range(0,len(data),16)) + '};\n')
print(len(data), 'bytes')
