import cv2
import numpy as np
import json
import argparse
import os

parser = argparse.ArgumentParser()
parser.add_argument('--n', type=int, default=30)
parser.add_argument('--out', type=str, default='data/samples')
args = parser.parse_args()

os.makedirs(args.out, exist_ok=True)

meta = []

for i in range(args.n):
    w, h = 800, 600
    img = np.zeros((h, w, 3), dtype=np.uint8)

    # random ellipse params
    cx = np.random.randint(100, w - 100)
    cy = np.random.randint(100, h - 100)
    a = np.random.randint(30, 150)
    b = np.random.randint(20, 100)
    angle = np.random.randint(0, 180)

    color = (255, 255, 255)
    thickness = -1

    cv2.ellipse(img, (cx, cy), (a, b), angle, 0, 360, color, thickness)

    # add random occluder
    if np.random.rand() < 0.4:
        rx = np.random.randint(50, 200)
        ry = np.random.randint(20, 150)
        px = np.random.randint(0, w - rx)
        py = np.random.randint(0, h - ry)

        cv2.rectangle(
            img,
            (px, py),
            (px + rx, py + ry),
            (0, 0, 0),
            -1
        )

   
    noise = (np.random.randn(h, w, 3) * 20).astype(np.int16)
    noisy = np.clip(
        img.astype(np.int16) + noise,
        0,
        255
    ).astype(np.uint8)

    fname = os.path.join(args.out, f'sample_{i:03d}.png')
    cv2.imwrite(fname, noisy)

    meta.append({
        'file': fname,
        'ellipse': [cx, cy, a, b, angle]
    })

with open(os.path.join(args.out, 'gt.json'), 'w') as f:
    json.dump(meta, f, indent=2)

print('Generated', args.n, 'images in', args.out)
