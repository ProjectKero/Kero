#!/usr/bin/env python3
"""Print any oracle.trace view of one function for one source variant.

    MWCC_ORACLE_ROOT=... python tools/oracle/dump.py UNIT FUNCTION variants.py VARIANT "{'schedule': True}"

Useful views (see mwcc-tools/docs/oracle.md):
    {'schedule': True}   every block's schedule before/after allocation, the
                         allocator's report per virtual register
    {'cse': True}        the global optimizer's CSE temporaries, in order,
                         where each is assigned (in place / where uses meet)
    {'ir': '1234'}       the linear IR of a source line at each CSE pass, the
                         propagations that touched it ('all': whole function)
The value-numbering view needs gc2 probes (not on 1.3.2). For the PCode at
every optimizer stage on 1.3.2 use stages.py (MWCC_ORACLE_STAGES hook).
"""
import ast
import sys

from _env import Engine, Unit, apply_edits, load_variants, unit_source, ROOT

unit_name, function, vfile, vname = sys.argv[1:5]
views = ast.literal_eval(sys.argv[5]) if len(sys.argv) > 5 else {'schedule': True}
views['text'] = True

with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    t = apply_edits(text, load_variants(vfile).get(vname, []), vname)
    r = engine.call_one('oracle.trace', handle=unit.handle, files={src: t}, function=function, views=views)
    print('\n'.join(r.get('text', [])))
