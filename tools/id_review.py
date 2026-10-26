#!/usr/bin/env python3
"""Builds a review sheet from a run of the ID-colour build: for each kind of
actor on screen, a reference image with its mask, and what the code calls it.

The build (tools/actor_id_colors.patch + tools/attract_force_course.patch, run
through tools/dolphin_run.py --window 4) alternates normal frames with frames
where every draw is flat-shaded in its actor's render slot colour, logs a
`SLOT n type= sub= shape= event= ...` line for every live slot every 240
frames, and an `ATTRACTCOURSE` line when each demo course loads. This tool

  1. decodes the ID frames (tools/id_frame_report.py) into per-pixel slots,
  2. pairs each with the nearest normal frame of the same window,
  3. looks up what each visible slot is from the nearest SLOT snapshot,
  4. keeps, per (course, type, code, shape), the frame where it is biggest
     and not cut off by the screen edge, and
  5. writes OUT/index.html with a normal crop and a masked crop per kind, the
     actor type, code name (include/game/ActorCode.h, docs/actor_codes.md) and
     shape index, for someone to say "that is / is not what the code says".

Usage:
    python tools/id_review.py TAG [--out DIR] [--min-pixels N]
TAG is the dolphin_run tag (build_nm/dolphin/TAG/{Dump/Frames,Logs}).
"""
import argparse
import html
import os
import re
import sys

import numpy as np
from PIL import Image, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import id_frame_report as idr  # noqa: E402

SLOT_RE = re.compile(r'SLOT (\d+) type=(\d+) sub=(\d+) shape=(\d+) event=(-?\d+) draw=(\d+) '
                     r'flags=([0-9a-f]+) pos=(\S+) (\S+) (\S+) (?:parent=(\d+) )?frame=(\d+)')
ANIM_RE = re.compile(r'ANIMATION (\d+) kind=(\d+) flags=(\w+) target=(\d+) parent=(\d+) offset=(-?\d+) frame=(\d+)')
COURSE_RE = re.compile(r'ATTRACTCOURSE step=(\d+) table=(\d+) course=(\d+) frame=(\d+)')
FRAME_RE = re.compile(r'framedump_(\d+)\.png')


def read(path, enc='latin-1'):
    with open(path, encoding=enc, errors='replace') as fh:
        return fh.read()


def course_names():
    """g_stateAssetTable index (= course index) -> db name."""
    text = read(os.path.join(ROOT, 'src/game/AssetTables.c'))
    body = text[text.index('g_stateAssetTable[52] = {'):]
    body = body[:body.index('};')]
    items = re.findall(r'"([^"]*)"|NULL', body)
    return {i: name for i, name in enumerate(items) if name}


def type_names():
    text = read(os.path.join(ROOT, 'include/game/Actor.h'))
    body = text[text.index('enum ActorType {'):]
    body = body[:body.index('};')]
    return {int(v, 0): n[len('ACTOR_TYPE_'):] for n, v in re.findall(r'(ACTOR_TYPE_\w+)\s*=\s*(\w+)', body)}


def code_names():
    text = read(os.path.join(ROOT, 'include/game/ActorCode.h'))
    return {int(v, 0): n[len('ACTOR_CODE_'):] for n, v in re.findall(r'(ACTOR_CODE_\w+)\s*=\s*(0x[0-9A-Fa-f]+)', text)}


def code_notes():
    notes = {}
    path = os.path.join(ROOT, 'docs/actor_codes.md')
    if os.path.exists(path):
        for line in read(path, 'utf-8').splitlines():
            m = re.match(r'\| (0x[0-9A-Fa-f]+) \| ([^|]*) \|', line)
            if m:
                notes[int(m.group(1), 16)] = m.group(2).strip()
    return notes


def animation_kinds():
    """AnimationKind value -> name (SCROLL, SPIN, ...)."""
    text = read(os.path.join(ROOT, 'include/game/AnimationNodeState.h'))
    body = text[text.index('enum AnimationKind {'):]
    body = body[:body.index('};')]
    return {int(v): n[len('ANIMATION_KIND_'):] for n, v in re.findall(r'(ANIMATION_KIND_\w+)\s*=\s*(\d+)', body)}


def load_names():
    """tools/id_names.txt: [(course, type name, shape, slot or None, name)]."""
    out = []
    path = os.path.join(ROOT, 'tools/id_names.txt')
    if not os.path.exists(path):
        return out
    for line in read(path, 'utf-8').splitlines():
        m = re.match(r'(\w+)\s+(\w+)\s+(\d+)(?:\s+slot=(\d+))?\s*=\s*(.+?)\s*$', line)
        if m and not line.lstrip().startswith('#'):
            out.append((m.group(1), m.group(2), int(m.group(3)), int(m.group(4)) if m.group(4) else None, m.group(5)))
    return out


def lookup_name(entries, course, type_name, shape, slot):
    """The name the user gave this (course, type, shape), a slot-specific line first."""
    best = None
    for c, t, sh, sl, name in entries:
        if (c, t, sh) == (course, type_name, shape) and sl in (None, slot):
            if sl is not None:
                return name
            best = best or name
    return best


def describe(typ, sub, shape, types, codes):
    """What an actor is, by type or actor code and shape (never by slot number)."""
    if typ in (3, 12) and sub != 0xFF and codes.get(sub):
        return '%s (shape %d)' % (codes[sub], shape)
    return '%s (shape %d)' % (types.get(typ, str(typ)), shape)


def driven_by(attrs, types, codes, name_of):
    """The 'driven by' line of a row: the kinds on the shape itself and the kinds on what it sits under."""
    parts = list(attrs.get('drivers', []))
    for kind, typ, sub, shape, slot in attrs.get('inherited', []):
        parts.append('%s of its parent %s' % (kind, name_of(typ, sub, shape, slot) or describe(typ, sub, shape, types, codes)))
    return '<br>driven by animation nodes: ' + ', '.join(sorted(set(parts))) if parts else ''


def parse_log(path):
    snaps = {}  # retrace -> {slot: attrs}
    courses = []  # (retrace, course index)
    anims = {}  # retrace -> [(node slot, kind, target slot)]
    for line in read(path).splitlines():
        m = ANIM_RE.search(line)
        if m:
            node, kind, _, target, parent, _, frame = m.groups()
            anims.setdefault(int(frame), []).append((int(node), int(kind), int(target)))
            continue
        m = SLOT_RE.search(line)
        if m:
            slot, typ, sub, shape, event, draw, flags, x, y, z, parent, frame = m.groups()
            snaps.setdefault(int(frame), {})[int(slot)] = dict(
                type=int(typ), sub=int(sub), shape=int(shape), event=int(event), draw=int(draw),
                flags=int(flags, 16), pos=(x, y, z), parent=int(parent or 0))
            continue
        m = COURSE_RE.search(line)
        if m:
            courses.append((int(m.group(4)), int(m.group(3))))
    # the retrace counter can tick in the middle of a dump: fold such a snapshot back into one
    merged = {}
    for t in sorted(snaps):
        key = max((k for k in merged if 0 <= t - k <= 3), default=None)
        merged.setdefault(t if key is None else key, {}).update(snaps[t])
    snaps = merged
    kinds = animation_kinds()
    for frame, nodes in anims.items():
        for node, kind, target in nodes:
            near = min(snaps, key=lambda t: abs(t - frame)) if snaps else None  # the node lines print just after the slot lines
            attrs = snaps[near].get(target) if near is not None and abs(near - frame) <= 3 else None
            if attrs is not None:
                attrs.setdefault('drivers', []).append(kinds.get(kind, str(kind)))
    # a node drives everything under its target: pass the drivers down the parent chain
    for snap in snaps.values():
        for attrs in snap.values():
            up, hops = attrs.get('parent', 0), 0
            while up and up in snap and hops < 8:
                for d in snap[up].get('drivers', []):
                    attrs.setdefault('inherited', []).append((d, snap[up]['type'], snap[up]['sub'], snap[up]['shape'], up))
                up, hops = snap[up].get('parent', 0), hops + 1
    return snaps, courses


def solid(mask):
    """The pixels whose whole 3x3 neighbourhood is in `mask`. The frame dump is
    filtered, so where two flat colours meet there is a band of blended pixels,
    and some of those decode as an unrelated slot; only a real surface survives."""
    inner = mask.copy()
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            inner &= np.roll(np.roll(mask, dy, 0), dx, 1)
    return inner


def frame_kind(ids):
    """'id' for a frame in ID colours, 'blank' for black/unusable, else 'normal'."""
    if float((ids == np.bincount(ids[ids >= 0].ravel()).argmax()).mean()) > 0.97 if (ids >= 0).any() else True:
        return 'blank'  # one colour all over: black, or a white screen that decodes as slot 999
    valid = float((ids >= 0).mean())
    lit = float((ids > 0).mean())
    if valid > 0.97 and lit > 0.15:
        return 'id'
    return 'blank' if float((ids == 0).mean()) > 0.985 else 'normal'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('tag')
    ap.add_argument('--out', default=os.path.join(ROOT, 'build', 'scratch', 'id_review'))
    ap.add_argument('--min-pixels', type=int, default=400)
    a = ap.parse_args()

    base = os.path.join(ROOT, 'build_nm', 'dolphin', a.tag)
    frames_dir = os.path.join(base, 'Dump', 'Frames')
    snaps, courses = parse_log(os.path.join(base, 'Logs', 'dolphin.log'))
    if not snaps:
        sys.exit('no SLOT lines in the log: was this the ID-colour build?')
    names, types, codes, notes = course_names(), type_names(), code_names(), code_notes()
    known = load_names()
    snap_times = sorted(snaps)

    nums = sorted(int(FRAME_RE.match(f).group(1)) for f in os.listdir(frames_dir) if FRAME_RE.match(f))
    kinds, decoded = {}, {}
    for n in nums:
        img = Image.open(os.path.join(frames_dir, 'framedump_%d.png' % n))
        ids = idr.decode(img)
        kinds[n] = frame_kind(ids)
        if kinds[n] == 'id':
            decoded[n] = ids
        elif kinds[n] == 'normal':
            lum = np.asarray(img.convert('L'))
            if lum.mean() < 15 or lum.std() < 8:
                kinds[n] = 'dark'  # a fade or a solid-colour loading screen: no use as a reference picture
    print('%d frames: %d ID, %d normal, %d blank' % (
        len(nums), len(decoded), sum(k == 'normal' for k in kinds.values()),
        sum(k == 'blank' for k in kinds.values())))

    # Frame number -> retrace count. The two do not tick together (the dump skips
    # frames), so fit n = slope * retrace + base through the start of each demo:
    # a demo is a run of non-black windows between long black gaps, and the
    # ATTRACTCOURSE line says when its course loaded.
    # A gap between demos is a window whose ID frames are all black (the normal frames of a
    # loading screen are real pictures, so they say nothing).
    window_blank = {}
    for n in nums:
        window_blank.setdefault(n // 50, []).append(kinds[n])
    window_blank = {w: [('id' not in ks and 'blank' in ks)] for w, ks in window_blank.items()}
    segments, cur = [], None
    for w in sorted(window_blank):
        if not all(window_blank[w]):
            if cur is None:
                cur = [w, w]
            else:
                cur[1] = w
        elif cur is not None and w - cur[1] >= 6:
            segments.append(cur)
            cur = None
    if cur is not None:
        segments.append(cur)
    segments = segments[-len(courses):]
    if len(segments) != len(courses):
        sys.exit('found %d demo segments for %d ATTRACTCOURSE lines' % (len(segments), len(courses)))
    starts = np.array([seg[0] * 50 for seg in segments], dtype=np.float64)
    loads = np.array([c[0] for c in courses], dtype=np.float64)
    slope, base = np.polyfit(loads, starts, 1)
    print('frame = %.3f * retrace + %.0f (fit residual max %.0f frames)' % (
        slope, base, np.abs(slope * loads + base - starts).max()))

    def retrace_of(n):
        return (n - base) / slope

    def course_at(retrace):
        cur = None
        for r, c in courses:
            if r <= retrace:
                cur = c
        return cur

    best = {}  # (course, type, sub, shape) -> record
    for n, ids in decoded.items():
        retrace = retrace_of(n)
        t = min(snap_times, key=lambda s: abs(s - retrace))
        snap = snaps[t]
        course = course_at(retrace)
        if course is None:
            continue
        partner = [m for m in (n - 1, n + 1, n - 2, n + 2, n - 3, n + 3) if kinds.get(m) == 'normal']
        if not partner:
            continue
        for slot in set(np.unique(ids).tolist()) - {-1, 0, 999}:
            attrs = snap.get(slot)
            mask = solid(ids == slot)
            count = int(mask.sum())
            # types 0 (freed), 2 (tree branch) and 7 (the whole static course, merged) are not actors
            # types 0 (freed) and 2 (tree branch) are not drawn actors
            if attrs is None or attrs['type'] in (0, 2) or count < a.min_pixels:
                continue
            ys, xs = np.nonzero(mask)
            h, w = ids.shape
            clipped = xs.min() == 0 or ys.min() == 0 or xs.max() == w - 1 or ys.max() == h - 1
            # render slots (type 4) are one model each, all shape 0: one row per slot
            key = (course, attrs['type'], attrs['sub'], attrs['shape'], slot if attrs['type'] == 4 else 0)
            score = count * (0.5 if clipped else 1.0)
            rec = best.get(key)
            if rec is None or score > rec['score']:
                best[key] = dict(score=score, frame=n, partner=partner[0], slot=slot, count=count,
                                 box=(int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())),
                                 attrs=attrs, n_slots=sum(1 for at in snap.values() if (at['type'], at['sub'], at['shape']) == (attrs['type'], attrs['sub'], attrs['shape'])))
    os.makedirs(a.out, exist_ok=True)
    rows = []
    for key in sorted(best, key=lambda k: k):
        course, typ, sub, shape, _ = key
        rec = best[key]
        normal = Image.open(os.path.join(frames_dir, 'framedump_%d.png' % rec['partner'])).convert('RGB')
        ids = decoded[rec['frame']]
        if normal.size != (ids.shape[1], ids.shape[0]):
            normal = normal.resize((ids.shape[1], ids.shape[0]))
        mask = ids == rec['slot']
        x0, y0, x1, y1 = rec['box']
        pad = max(40, int(0.35 * max(x1 - x0, y1 - y0)))
        cx0, cy0 = max(0, x0 - pad), max(0, y0 - pad)
        cx1, cy1 = min(ids.shape[1], x1 + pad + 1), min(ids.shape[0], y1 + pad + 1)
        arr = np.asarray(normal).copy()
        plain = Image.fromarray(arr[cy0:cy1, cx0:cx1])
        shown = arr.copy()
        tint = np.array([255, 40, 200], dtype=np.float32)
        shown[mask] = (shown[mask] * 0.35 + tint * 0.65).astype(np.uint8)
        edge = mask & ~(np.roll(mask, 1, 0) & np.roll(mask, -1, 0) & np.roll(mask, 1, 1) & np.roll(mask, -1, 1))
        shown[edge] = (255, 255, 0)
        masked = Image.fromarray(shown[cy0:cy1, cx0:cx1])
        scale = max(1, min(3, 320 // max(1, plain.width)))
        stem = '%s_t%d_c%d_s%d' % (names[course].replace('.db', ''), typ, sub, shape)
        if typ == 4:
            stem += '_slot%d' % rec['slot']
        for suffix, img in (('ref', plain), ('mask', masked)):
            img.resize((img.width * scale, img.height * scale), Image.NEAREST).save(
                os.path.join(a.out, '%s_%s.png' % (stem, suffix)))
        code = codes.get(sub) if typ in (3, 12) and sub != 0xFF else None
        rows.append(dict(course=names[course], type=typ, sub=sub, shape=shape, stem=stem, rec=rec, code=code,
                         note=notes.get(sub, '') if code else
                         ('the whole static course merged into one mesh' if typ == 7 else '')))

    with open(os.path.join(a.out, 'index.html'), 'w', encoding='utf-8') as fh:
        fh.write('<!doctype html><meta charset="utf-8"><title>Actor identity review</title>'
                 '<style>body{font:14px system-ui;margin:16px;background:#111;color:#ddd}'
                 'table{border-collapse:collapse}td{vertical-align:top;padding:8px;border-top:1px solid #333}'
                 'img{image-rendering:pixelated;margin-right:6px}h2{margin-top:28px}code{color:#fc6}'
                 '.n{color:#999}</style><h1>Actor identity review</h1>'
                 '<p>Left: the frame. Right: the same crop with the actor\'s pixels tinted. For each row: is the '
                 'name the code gives it right?</p>')
        cur = None
        for r in rows:
            if r['course'] != cur:
                if cur is not None:
                    fh.write('</table>')
                cur = r['course']
                fh.write('<h2>%s</h2><table>' % html.escape(cur))
            tname = types.get(r['type'], str(r['type']))
            who = ('code <code>0x%02X %s</code>' % (r['sub'], r['code'])) if r['code'] else \
                  ('type <code>%s</code>' % html.escape(tname))
            if r['type'] in (3, 12) and r['sub'] == 0xFF:
                who = 'type <code>%s</code>, no actor code (an ordinary model node)' % html.escape(tname)
            elif r['type'] in (3, 12) and not r['code']:
                who = 'code <code>0x%02X</code> (no name yet)' % r['sub']
            given = lookup_name(known, r['course'].replace('.db', ''), tname, r['shape'], r['rec']['slot'])
            if given:
                who = '<span style="color:#8f8">%s</span> &mdash; %s' % (html.escape(given), who)
            fh.write('<tr><td><img src="%s_ref.png"><img src="%s_mask.png"></td><td>'
                     '<b>%s</b>, shape %d<br>%s<br><span class="n">slot %d, %d px, event %d, '
                     '%d slot(s) of this kind; frame %d</span></td></tr>' % (
                         r['stem'], r['stem'], who, r['shape'],
                         html.escape(r['note']) + driven_by(r['rec']['attrs'], types, codes, lambda t, sb, sh, sl, c=r['course']: lookup_name(known, c.replace('.db', ''), types.get(t, str(t)), sh, sl)),
                         r['rec']['slot'], r['rec']['count'], r['rec']['attrs']['event'],
                         r['rec']['n_slots'], r['rec']['frame']))
        fh.write('</table>')
    print('%d kinds -> %s' % (len(rows), os.path.join(a.out, 'index.html')))


if __name__ == '__main__':
    main()
