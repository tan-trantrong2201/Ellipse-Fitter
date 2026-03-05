import json
import argparse
import math
import numpy as np
from pathlib import Path

parser = argparse.ArgumentParser()
parser.add_argument('--gt', required=True)
parser.add_argument('--pred', required=True)
args = parser.parse_args()

gt = json.load(open(args.gt))
pred = json.load(open(args.pred))


gtmap = {Path(x['file']).name: x for x in gt}
pmap = {Path(x['file']).name: x for x in pred}

rmse_list = []

for k, v in gtmap.items():
    if k in pmap:
        g = v['ellipse']
        p = pmap[k]

        dx = (g[0] - p['cx']) ** 2 + (g[1] - p['cy']) ** 2
        da = (g[2] - p['major']) ** 2 + (g[3] - p['minor']) ** 2

        rmse = math.sqrt((dx + da) / 2.0)
        rmse_list.append(rmse)

print('Mean RMSE across matched images:', np.mean(rmse_list))
