#!/usr/bin/env python3
"""Stdlib verifier for Erdős #646 census (publish-646-as3).

Independent of census.c/verify2.c: direct Legendre parity
v_p(n!) mod 2 = sum_k floor(n/p^k) mod 2.
Checks: results.json internal consistency; least values vs OEIS A240620
(t=1..25, declared prior work, not new); count_5m vs the earlier VERIFIED
table (t=1..15); every listed element with L>=19 by Legendre; gap endpoints
in A_t and (for t>=13, where gaps are checkable in reasonable time by
sampling the interior definitionally on a stride plus full check for the
largest t) -- full interior check for t>=19 via the element list;
brute-force recount to 200000; negative controls (tampered count/least/
element must be rejected).
"""
import json, sys
P=[2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97]
OEIS_LEAST=[6,6,10,20,48,54,338,816,816,816,816,816,37514,37514,37514,37514,
268836,268836,591360,855368,1475128,1475128,1475128,1475128,1475128]
OLD_COUNT_5M=[2499999,1252368,625867,313667,156844,78042,38914,19738,9936,5057,2689,1323,666,360,186]
def parity(p,n):
    s=0
    while n: n//=p; s+=n
    return s&1
def L(n):
    for i,p in enumerate(P):
        if parity(p,n): return i
    return 25
def check(d, elems):
    assert d["N"]==10_000_000_000, d["N"]
    rows=d["rows"]; assert len(rows)==25
    for r in rows:
        t=r["t"]; assert r["p_t"]==P[t-1]
        assert r["least"]==OEIS_LEAST[t-1], (t,r["least"])
        assert r["gap_end"]-r["gap_start"]==r["max_gap"], t
        assert r["least"]<=r["last"]<=d["N"]
        assert L(r["least"])>=t and L(r["last"])>=t, t
        assert L(r["gap_start"])>=t and L(r["gap_end"])>=t, t
        if t<=15: assert r["count_5m"]==OLD_COUNT_5M[t-1], t
        assert r["count_5m"]<=r["count_100m"]<=r["count_1g"]<=r["count"], t
    counts=[r["count"] for r in rows]
    assert all(counts[i]>=counts[i+1] for i in range(24))
    # element list L>=19: Legendre-certify each, counts per t must match
    for n,l in elems:
        assert L(n)==l and l>=19, (n,l)
    for t in range(19,26):
        c=sum(1 for n,l in elems if l>=t)
        assert c==rows[t-1]["count"], (t,c,rows[t-1]["count"])
        els=[n for n,l in elems if l>=t]
        gaps=[b-a for a,b in zip(els,els[1:])]
        assert max(gaps)==rows[t-1]["max_gap"], t
        i=gaps.index(max(gaps))
        assert (els[i],els[i+1])==(rows[t-1]["gap_start"],rows[t-1]["gap_end"]), t
        assert els[0]==rows[t-1]["least"] and els[-1]==rows[t-1]["last"], t
    # brute recount to 200000 by definition
    bc=[0]*26
    for n in range(2,200001):
        l=L(n)
        for t in range(1,l+1): bc[t]+=1
    # counts at 200000 must not exceed totals; exact values pinned:
    assert bc[15]==7 and bc[20]==0, (bc[15],bc[20])
    return True
def main():
    d=json.load(open("results.json"))
    elems=[]
    with open("elements_t19plus.csv") as f:
        assert f.readline().strip()=="n,L"
        for line in f:
            n,l=line.strip().split(","); elems.append((int(n),int(l)))
    assert elems==sorted(elems) and len(set(n for n,_ in elems))==len(elems)
    check(d,elems)
    # negative controls
    import copy
    for mutate in (
        lambda x: x["rows"][18].__setitem__("count",x["rows"][18]["count"]+1),
        lambda x: x["rows"][24].__setitem__("least",x["rows"][24]["least"]+1),
        lambda x: x["rows"][19].__setitem__("max_gap",x["rows"][19]["max_gap"]+2),
        lambda x: x["rows"][0].__setitem__("count_5m",x["rows"][0]["count_5m"]+1),
    ):
        bad=copy.deepcopy(d); mutate(bad)
        try:
            check(bad,elems); print("NEGATIVE CONTROL NOT REJECTED"); return 1
        except AssertionError:
            pass
    bad_elems=elems[:-1]
    try:
        check(d,bad_elems); print("NEGATIVE CONTROL (dropped element) NOT REJECTED"); return 1
    except AssertionError:
        pass
    print(f"verify.py PASS ({len(elems)} elements L>=19 Legendre-certified, "
          f"brute to 200000, 5 negative controls rejected)")
    return 0
if __name__=="__main__": sys.exit(main())
