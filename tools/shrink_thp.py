"""Cuts a THP movie down to its first N frames, so Dolphin test runs don't
sit through full cutscenes (the story intro alone is 2.5 minutes).

usage: python tools/shrink_thp.py IN.thp OUT.thp [--frames N]

Frames are stored back to back from movieDataOffset; each starts with the
total size of the NEXT frame (the first frame's size is in the header).
The result keeps the first N frames and fixes numFrames, movieDataSize and
finalFrameDataOffset; the last frame's next-size points back at frame 0,
as a looping player expects. Audio stays interleaved in the kept frames.
"""
import argparse
import struct

HEADER = struct.Struct('>4sIIIfIIIIIII')


def shrink(data, frames):
    (magic, version, buf_size, audio_max, frame_rate, num_frames, first_size, movie_size,
     comp_off, offset_off, movie_off, final_off) = HEADER.unpack_from(data)
    if magic != b'THP\0':
        raise ValueError('not a THP file')
    if offset_off != 0:
        raise ValueError('frame offset tables are not handled')
    frames = min(frames, num_frames)

    offset, size, last = movie_off, first_size, movie_off
    for _ in range(frames):
        last = offset
        next_size = struct.unpack_from('>I', data, offset)[0]
        offset += size
        size = next_size

    out = bytearray(data[:offset])
    struct.pack_into('>I', out, last, first_size)
    HEADER.pack_into(out, 0, magic, version, buf_size, audio_max, frame_rate, frames, first_size,
                     offset - movie_off, comp_off, offset_off, movie_off, last)
    return bytes(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src')
    ap.add_argument('dst')
    ap.add_argument('--frames', type=int, default=30)
    args = ap.parse_args()
    with open(args.src, 'rb') as f:
        data = f.read()
    out = shrink(data, args.frames)
    with open(args.dst, 'wb') as f:
        f.write(out)
    print(f'{args.src}: {len(data)} -> {len(out)} bytes')


if __name__ == '__main__':
    main()
