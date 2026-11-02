#!/usr/bin/env python3
"""The egg and item offers the opponents make after a won Champion hole, read from the decompiled award scripts.

Each world has an award script (award.db, fr_award.db, ct_award.db, ic_award.db, sp_award.db). After a won hole it calls
GrowFrogs() and then switches on the opponent's character id; each case runs a routine that offers to sell a frog egg
(GiveFrogEgg) or items (AddItemToInventory) for money (TrySpendResultsMoney).
"""
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

WORLD_OF_AWARD = {'award': 'Ribbetopia', 'fr_award': 'Lavatron', 'ct_award': 'Techtron',
                  'ic_award': 'Frosticle', 'sp_award': 'Hypnotron'}

def _unlock_bits():
    """UNLOCK_MASK_ name -> bit number, from SaveSlotState.h."""
    text = open(os.path.join(ROOT, 'include', 'game', 'SaveSlotState.h'), encoding='utf-8').read()
    return {m.group(1): int(m.group(2), 0).bit_length() - 1
            for m in re.finditer(r'^#define (UNLOCK_MASK_\w+) (0x[0-9A-Fa-f]+)', text, re.M)}


UNLOCK_BIT = _unlock_bits()
CASE = re.compile(r'case (\d+):(.*?)(?=\n {16}case |\Z)', re.S)
SUB = re.compile(r'^(sub_\w+)\(\) \{\n(.*?)^\}', re.M | re.S)
CALL = re.compile(r'(sub_\w+)\(\);')


def offers():
    """[(world, character id, price, frog ids, item ids, unlock-mask bits)] for every opponent routine that sells something."""
    out = []
    for name, world in WORLD_OF_AWARD.items():
        path = os.path.join(ROOT, 'docs', 'event_scripts_c', name + '.c')
        text = open(path, encoding='utf-8').read().replace('\r\n', '\n')
        subs = {m.group(1): m.group(2) for m in SUB.finditer(text)}
        start = text.index('GrowFrogs();')
        switch = text.index('switch (local_', start)
        end = text.index('\n                }', switch)
        for cm in CASE.finditer(text[switch:end]):
            m = CALL.search(cm.group(2))
            if not m or m.group(1) not in subs:
                continue
            body = subs[m.group(1)]
            out.append((world, int(cm.group(1)),
                        [int(x) for x in re.findall(r'TrySpendResultsMoney\((\d+)\)', body)],
                        [int(x) for x in re.findall(r'GiveFrogEgg\((\d+)\)', body)],
                        [int(x) for x in re.findall(r'AddItemToInventory\((\d+)\)', body)],
                        [UNLOCK_BIT[x] for x in re.findall(r'ApplyUnlockMask\((\w+)\)', body + cm.group(2))]))
    return out


if __name__ == '__main__':
    for o in offers():
        print(o)
