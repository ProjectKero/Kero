#!/usr/bin/env python3
"""Reads frames from the ID-colour build (tools/actor_id_colors.patch) and says
which render slot owns each pixel.

The build flat-shades every draw in the colour of the render slot of the actor
it belongs to: R, G, B are the decimal digits of the slot (ones, tens,
hundreds), each scaled by 28; black is "no actor" and slot 999 is an actor
without a render slot.

Usage:
    python tools/id_frame_report.py ID_FRAME.png [--db city3.db] [--normal NORMAL.png]
                                    [--out DIR] [--min-pixels N]

Prints, per slot, the pixel count, bounding box and (with --db) the pool node's
shape index and event. With --normal (the same frame from a normal build of the
same deterministic run) it writes DIR/slot_<n>.png, the normal frame cropped to
the slot's bounding box with everything outside the slot's pixels dimmed.
"""
import argparse
import os
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

STEP = 28


def decode(img):
    """(H, W) array of slot ids, -1 where the pixel is not a valid ID colour."""
    px = np.asarray(img.convert('RGB')).astype(np.int32)
    digits = np.rint(px / STEP).astype(np.int32)
    exact = (np.abs(px - digits * STEP) <= 6).all(axis=2) & (digits <= 9).all(axis=2)
    ids = digits[..., 0] + digits[..., 1] * 10 + digits[..., 2] * 100
    return np.where(exact, ids, -1)


def pool_nodes(db):
    import actor_shapes
    import kerovm_sim as vm
    data = vm.load_blob(os.path.join('orig', 'GKREB2', 'files', db))
    return {slot: (node, shape, event)
            for node, shape, _depth, _flags, event, slot, _pos in actor_shapes.pool_records(data)}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('frame')
    ap.add_argument('--db')
    ap.add_argument('--normal')
    ap.add_argument('--out', default='build/scratch/id_report')
    ap.add_argument('--min-pixels', type=int, default=50)
    a = ap.parse_args()

    ids = decode(Image.open(a.frame))
    nodes = pool_nodes(a.db) if a.db else {}
    normal = Image.open(a.normal).convert('RGB') if a.normal else None
    if normal is not None:
        os.makedirs(a.out, exist_ok=True)
    total = ids.size
    print('frame %s: %d valid-colour pixels of %d' % (a.frame, int((ids >= 0).sum()), total))
    for slot in sorted(set(np.unique(ids).tolist()) - {-1, 0}):
        mask = ids == slot
        n = int(mask.sum())
        if n < a.min_pixels:
            continue
        ys, xs = np.nonzero(mask)
        x0, x1, y0, y1 = xs.min(), xs.max(), ys.min(), ys.max()
        info = ''
        if slot in nodes:
            node, shape, event = nodes[slot]
            info = '  pool node %d shape %d event %d' % (node, shape, event)
        elif a.db:
            info = '  (not a pool node of %s)' % a.db
        print('slot %3d  %7d px  box (%d,%d)-(%d,%d)%s' % (slot, n, x0, y0, x1, y1, info))
        if normal is not None:
            arr = np.asarray(normal.resize((ids.shape[1], ids.shape[0]))).copy()
            arr[~mask] = (arr[~mask] * 0.25).astype(np.uint8)
            Image.fromarray(arr[y0:y1 + 1, x0:x1 + 1]).save(os.path.join(a.out, 'slot_%d.png' % slot))


if __name__ == '__main__':
    main()
