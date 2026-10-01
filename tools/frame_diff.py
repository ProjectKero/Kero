"""Compares the dumped frames of two Dolphin runs (tools/dolphin_run.py)
frame by frame and reports where they first differ.

usage: python tools/frame_diff.py RUN_A RUN_B [--threshold T] [--sheet OUT.png]
                                  [--around N]

RUN_A and RUN_B are run tags (build_nm/dolphin/TAG) or Frames directories.
Both runs must have played the same movie; only frame numbers kept by both
are compared. A frame differs when its mean absolute pixel difference
(0-255) is above --threshold (default 1.0). Prints every compared frame's
difference summary and the first differing frame; --sheet writes a picture
of A, B and their amplified difference at that frame (or --around N).
"""
import argparse
import os
import re

from PIL import Image, ImageChops, ImageDraw, ImageStat

FRAME = re.compile(r'framedump_(\d+)\.png$')


def frames_dir(arg):
    path = os.path.join('build_nm', 'dolphin', arg, 'Dump', 'Frames')
    return path if os.path.isdir(path) else arg


def kept(directory):
    out = {}
    for name in os.listdir(directory):
        m = FRAME.match(name)
        if m:
            out[int(m.group(1))] = os.path.join(directory, name)
    return out


def difference(path_a, path_b):
    try:
        a = Image.open(path_a).convert('RGB')
        b = Image.open(path_b).convert('RGB')
    except OSError:  # a frame still being written
        return 0.0, None
    if a.size != b.size:
        return 255.0, None
    diff = ImageChops.difference(a, b)
    return sum(ImageStat.Stat(diff).mean) / 3, diff


def write_sheet(path_a, path_b, number, out):
    a = Image.open(path_a).convert('RGB')
    b = Image.open(path_b).convert('RGB')
    diff = ImageChops.difference(a, b).point(lambda v: min(255, v * 8))
    w, h = a.size
    sheet = Image.new('RGB', (w * 3 // 2, h // 2 + 18))
    for i, im in enumerate((a, b, diff)):
        sheet.paste(im.resize((w // 2, h // 2)), (i * w // 2, 18))
    draw = ImageDraw.Draw(sheet)
    draw.text((4, 3), f'frame {number}: A | B | difference x8', fill=(255, 255, 0))
    sheet.save(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('a')
    ap.add_argument('b')
    ap.add_argument('--threshold', type=float, default=1.0)
    ap.add_argument('--sheet')
    ap.add_argument('--around', type=int)
    args = ap.parse_args()
    da, db = frames_dir(args.a), frames_dir(args.b)
    fa, fb = kept(da), kept(db)
    common = sorted(set(fa) & set(fb))
    if not common:
        raise SystemExit('no frame numbers in common')
    first = None
    worst = (0.0, None)
    for n in common:
        d, _ = difference(fa[n], fb[n])
        if d > worst[0]:
            worst = (d, n)
        if d > args.threshold and first is None:
            first = n
    print(f'{len(common)} common frames ({common[0]}..{common[-1]}); largest mean difference '
          f'{worst[0]:.2f} at frame {worst[1]}')
    if first is None:
        print(f'identical within {args.threshold}')
    else:
        print(f'first differing frame: {first}')
    target = args.around or first or worst[1]
    if args.sheet and target in fa:
        write_sheet(fa[target], fb[target], target, args.sheet)
        print(f'sheet for frame {target} -> {args.sheet}')


if __name__ == '__main__':
    main()
