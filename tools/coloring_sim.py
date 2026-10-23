#!/usr/bin/env python3
"""Replay MWCC 1.3.2's GPR coloring on a graph dumped by coloring_trace.py.

    python tools/coloring_trace.py --all src/<unit>.c <Func> > graph.txt
    python tools/coloring_sim.py graph.txt

simulate() follows the decomp's Coloring_SimplifyGraph and
Coloring_SelectColors (backend/Coloring.c): passes over the nodes in
increasing number, pushing every node of degree below K; the spill pick
by cost/degree when a pass removes nothing; then coloring in reverse
push order, a node taking the lowest free claimed register, or claiming
the next callee-saved one from r31 down. Run as a script it checks that
the replay gives the dump's own registers. Import it to edit the graph
(renumber a node, add an edge) and see which edit gives retail's
registers: that says what the source has to change.
"""
import re
def parse(path):
    t=open(path).read()
    K=int(re.search(r'K=(\d+)',t).group(1))
    nodes={}; order=[]
    for l in t.splitlines():
        m=re.match(r'\s+v(\d+) (\S+) deg=(\d+) flags=(\w+) cost=(\d+) -> r(\d+)\s+nbrs: (.*?) \| ?(.*)$',l)
        if not m: continue
        v=int(m.group(1)); order.append(v)
        virt=[int(x[1:]) for x in m.group(7).split()]
        phys=[int(x[1:]) for x in m.group(8).split()]
        nodes[v]=dict(name=m.group(2),deg=int(m.group(3)),flags=int(m.group(4),16),cost=int(m.group(5)),reg=int(m.group(6)),nb=virt+phys)
    return K,nodes,order
def simulate(K,nodes,used_phys=(1,2,13)):
    N=max(nodes)+1
    deg={v:n['deg'] for v,n in nodes.items()}
    removed=set(); stack=[]
    skip={v for v,n in nodes.items() if n['flags']&6}
    def passes():
        while True:
            rem=[]; changed=False
            for v in range(32,N):
                if v not in nodes or v in removed or v in skip: continue
                if deg[v]<K:
                    for u in nodes[v]['nb']:
                        if u in deg: deg[u]-=1
                    removed.add(v); stack.append(v); changed=True
                else: rem.insert(0,v)
            if not changed: return rem
    rem=passes()
    while rem:
        best=rem[0]; bc=nodes[best]['cost']/max(deg[best],1)
        for v in rem[1:]:
            c=nodes[v]['cost']/max(deg[v],1)
            if c<bc: best,bc=v,c
        for u in nodes[best]['nb']:
            if u in deg: deg[u]-=1
        removed.add(best); stack.append(best)
        rem=passes()
    colors={r for r in range(13) if r not in used_phys}
    claimed=[r for r in range(31,13,-1) if r not in used_phys]
    phys={}
    for v in reversed(stack):
        avail=set(colors)
        for u in nodes[v]['nb']:
            if u<32: avail.discard(u)
            elif u in phys: avail.discard(phys[u])
        if avail: phys[v]=min(avail)
        else:
            r=claimed.pop(0); colors.add(r); phys[v]=r
    return phys,list(reversed(stack))
if __name__=='__main__':
    import sys
    K,nodes,order=parse(sys.argv[1])
    phys,col=simulate(K,nodes)
    bad=[(v,nodes[v]['reg'],phys.get(v)) for v in nodes if nodes[v]['reg']!=phys.get(v) and not nodes[v]['flags']&6]
    print('order matches:',col==[v for v in order if not nodes[v]['flags']&6],' mismatched colors:',len(bad),bad[:10])
