"""Writes a Dolphin input movie (.dtm) for controller port 1, for driving
the game through its menus in an unattended Dolphin run (`-m movie.dtm`).

usage: python tools/make_dtm.py OUT.dtm SCRIPT [GAME_ID]

SCRIPT is comma-separated steps `count:buttons`, where count is a number of
pad polls (the game polls about 4 times per frame) and buttons is a
`+`-joined subset of start a b x y z up down left right l r (empty = none),
plus analog values `sxN` `syN` (main stick) and `cxN` `cyN` (C-stick), N in
0-255 with 128 centred (sy255 is full up, sx0 full left), and `ltN` `rtN`
(trigger depth):
    600:,20:a,460:,20:start+a,460:,120:sy255,60:sx255+sy200

A step `@FILE^N` stands for the first N polls of another movie, so a long
prefix that reaches a screen can be reused:
    @nav_disc.dtm^5300,600:,240:sy255

GAME_ID must match what Dolphin reports for the booted executable, or it
cancels playback at boot (logging "The recorded game (X) is not the same as
the selected game (Y)"). The extracted retail folder boots as GKREB2; an ELF
gets "ID-<file name>", of which only the first 6 characters are compared
(ID-mai for main_trapped.elf, the default).

The header layout follows Dolphin's Movie.h (DTMHeader, ControllerState).
"""
import struct
import sys

BUTTONS = {'start': 0, 'a': 1, 'b': 2, 'x': 3, 'y': 4, 'z': 5,
           'up': 6, 'down': 7, 'left': 8, 'right': 9, 'l': 10, 'r': 11}
IS_CONNECTED = 14


ANALOG = {'lt': 1, 'rt': 2, 'sx': 3, 'sy': 4, 'cx': 5, 'cy': 6}


def pad_state(tokens):
    """One ControllerState: button bits, then the left and right triggers,
    main stick and C-stick (centred unless a token sets them)."""
    bits = 1 << IS_CONNECTED
    analog = [0, 0, 0, 128, 128, 128, 128]
    for t in tokens:
        if t[:2] in ANALOG and t[2:].isdigit():
            analog[ANALOG[t[:2]]] = max(0, min(255, int(t[2:])))
        else:
            bits |= 1 << BUTTONS[t]
    return struct.pack('<H6B', bits, *analog[1:])


def parse_script(script):
    """The list of per-poll ControllerStates a script describes."""
    polls = []
    for step in script.split(','):
        if step.startswith('@'):
            path, _, count = step[1:].rpartition('^')
            with open(path, 'rb') as f:
                data = f.read()[256:]
            polls += [data[i * 8:(i + 1) * 8] for i in range(int(count))]
            continue
        count, _, buttons = step.partition(':')
        polls += [pad_state([b for b in buttons.split('+') if b])] * int(count)
    return polls


def write_movie(out, script, game_id='ID-mai'):
    polls = parse_script(script)
    with open(out, 'wb') as f:
        f.write(header(len(polls), game_id))
        f.write(b''.join(polls))
    return len(polls)


def header(poll_count, game_id):
    h = bytearray(256)
    h[0:4] = b'DTM\x1a'
    h[4:10] = game_id.encode().ljust(6, b'\0')[:6]
    h[11] = 1  # controllers: a GameCube pad in port 1
    # frameCount, inputCount, lagCount, uniqueID, numRerecords
    struct.pack_into('<QQQQI', h, 13, poll_count, poll_count, 0, 0, 0)
    # tickCount: playback ends once emulated time passes it, so 0 would end
    # the movie at the first poll.
    struct.pack_into('<Q', h, 237, 1 << 62)
    return bytes(h)


def main():
    if len(sys.argv) not in (3, 4):
        raise SystemExit(__doc__)
    out, script = sys.argv[1], sys.argv[2]
    game_id = sys.argv[3] if len(sys.argv) == 4 else 'ID-mai'
    print(f'{write_movie(out, script, game_id)} polls -> {out}')


if __name__ == '__main__':
    main()
