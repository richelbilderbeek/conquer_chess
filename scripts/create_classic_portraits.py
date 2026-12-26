#!/usr/bin/env python3
"""
Creates the portraits of the Classic pieces (R9.28),
in the style of the other portraits of the game:
airbrushed, glossy, with steel and gold colors and dramatic light.

These are adapted from the original portraits,
which are in resources/textures/portraits/obsolete,
using the larger pictures they were cut from, if present.
See resources/textures/portraits/README.md for the sources and licences.

Usage, from the project root:

  python3 scripts/create_classic_portraits.py
"""
import os

import cv2
import numpy as np
def find_source(small_path, full_path):
    small = cv2.imread(small_path)
    if not full_path or not os.path.exists(full_path):
        return small
    full = cv2.imread(full_path)
    best = (-1, None)
    for side in range(128, min(full.shape[:2]) + 1, 4):
        t = cv2.resize(small, (side, side), interpolation=cv2.INTER_AREA if side < 128 else cv2.INTER_CUBIC)
        r = cv2.matchTemplate(full, t, cv2.TM_CCOEFF_NORMED)
        _, mx, _, loc = cv2.minMaxLoc(r)
        if mx > best[0]:
            best = (mx, (loc, side))
    score, (loc, side) = best
    if score < 0.8:
        return small
    x, y = loc
    return full[y:y + side, x:x + side]

def restyle(img, size=512):
    img = cv2.resize(img, (size, size), interpolation=cv2.INTER_CUBIC)
    # Smooth, airbrushed surfaces, as in the other portraits
    # Normalize the exposure, so that dark and bright sources look alike
    lab = cv2.cvtColor(img, cv2.COLOR_BGR2LAB)
    l = lab[..., 0].astype(np.float32)
    lo, hi = np.percentile(l, 2), np.percentile(l, 98)
    lab[..., 0] = np.clip((l - lo) * 235 / max(hi - lo, 1) + 10, 0, 255).astype(np.uint8)
    img = cv2.cvtColor(lab, cv2.COLOR_LAB2BGR)
    paint = img
    for _ in range(4):
        paint = cv2.bilateralFilter(paint, 9, 30, 7)
    # Keep a little of the fine detail, to avoid a flat, cartoon look
    paint = cv2.addWeighted(paint, 0.8, cv2.GaussianBlur(img, (0, 0), 1.2), 0.2, 0)
    # Strong local contrast, for a glossy look
    lab = cv2.cvtColor(paint, cv2.COLOR_BGR2LAB)
    l, a, b = cv2.split(lab)
    l = cv2.createCLAHE(clipLimit=3.0, tileGridSize=(3, 3)).apply(l)
    # Steel and gold: lower saturation, then a warm tint in the light
    a = cv2.addWeighted(a, 0.6, np.full_like(a, 128), 0.4, 0)
    b = cv2.addWeighted(b, 0.6, np.full_like(b, 132), 0.4, 0)
    paint = cv2.cvtColor(cv2.merge([l, a, b]), cv2.COLOR_LAB2BGR).astype(np.float32) / 255
    lum = paint.mean(axis=2, keepdims=True)
    gold = np.array([0.35, 0.72, 1.0], np.float32)   # BGR
    steel = np.array([0.85, 0.75, 0.62], np.float32)
    tint = lum * gold + (1 - lum) * steel
    paint = paint * (0.55 + 0.45 * tint)
    # Glossy highlights
    spec = np.clip((lum - 0.65) / 0.35, 0, 1) ** 2
    spec = cv2.GaussianBlur(spec, (0, 0), 3)[..., None]
    paint = paint + 0.35 * spec
    # Dramatic light: dark around a lit face
    yy, xx = np.mgrid[0:size, 0:size].astype(np.float32)
    d = np.sqrt(((xx - size / 2) / (size * 0.5)) ** 2 + ((yy - size * 0.4) / (size * 0.55)) ** 2)
    v = np.clip(1.2 - 0.8 * d ** 2.0, 0.2, 1.15)[..., None]
    paint = paint * v
    # Contrast curve
    paint = np.clip(paint, 0, 1)
    paint = paint * paint * (3 - 2 * paint)
    out = (paint * 255).astype(np.uint8)
    blur = cv2.GaussianBlur(out, (0, 0), 1.5)
    return cv2.addWeighted(out, 1.4, blur, -0.4, 0)

def main():
    folder = 'resources/textures/portraits'
    for color in ['white', 'black']:
        for piece_type in ['king', 'queen', 'rook', 'bishop', 'knight', 'pawn']:
            name = f'classic_{color}_{piece_type}_portrait'
            fulls = sorted(
                f for f in os.listdir(folder) if f.startswith(name + '_full')
            )
            full = os.path.join(folder, fulls[0]) if fulls else None
            original = os.path.join(folder, 'obsolete', name + '.jpg')
            portrait = restyle(find_source(original, full))
            cv2.imwrite(
                os.path.join(folder, name + '.jpg'),
                portrait,
                [cv2.IMWRITE_JPEG_QUALITY, 92]
            )


if __name__ == '__main__':
    main()
