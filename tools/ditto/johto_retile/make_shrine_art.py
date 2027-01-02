#!/usr/bin/env python3
"""The Dragon Shrine: candles on white rings and the elder's cushion, over the floor of Lance's room. art/shrine.png"""
from pathlib import Path
from PIL import Image, ImageDraw
INK, GREY, PALE, WHITE = (82, 82, 99), (123, 123, 148), (173, 181, 206), (255, 255, 255)
out = Image.new("RGBA", (64, 32)); d = ImageDraw.Draw(out)
d.ellipse([1, 2, 30, 30], outline=WHITE); d.ellipse([2, 3, 29, 29], outline=WHITE); d.ellipse([5, 6, 26, 26], outline=WHITE)
d.ellipse([10, 20, 21, 25], fill=GREY, outline=INK)          # the stand
d.rectangle([13, 11, 18, 22], fill=WHITE, outline=INK); d.line([17, 12, 17, 21], fill=PALE)
d.polygon([(15, 3), (16, 3), (18, 7), (17, 10), (14, 10), (13, 7)], fill=(247, 140, 66)); d.rectangle([15, 6, 16, 9], fill=(255, 222, 132))
d.rounded_rectangle([33, 1, 62, 30], 2, fill=(206, 90, 82), outline=INK)
d.rectangle([35, 3, 60, 28], outline=(255, 222, 132)); d.rectangle([39, 7, 56, 24], outline=(247, 140, 66))
for x, y in ((42, 10), (52, 10), (42, 20), (52, 20)): d.rectangle([x, y, x + 1, y + 1], fill=(255, 222, 132))
out.save(Path(__file__).resolve().parent / "art" / "shrine.png")
