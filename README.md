# Erdős problem #646 — even factorial valuations: exact census to 10^10, t=1..25

**Finite partial result only. No complete solution, no prize** (#646 has no
prize and was already answered yes by Berend 1997, with bounded gaps; Lean
formalisation recorded). This package extends the earlier census by the same
author (t≤15, n≤5·10^6, Erdős Problem a Day VERIFIED 2026-12-27, submission
gtpfsr) by a factor 2000 in range and to t=25. It claims no infinitude,
density or gap-bound result.

## Problem and prior work (declared)

#646: given distinct primes p1..pt, are there infinitely many n such that
v_{pi}(n!) is even for every i? Berend (1997) proved yes, with bounded gaps
depending on the primes; Hajdu–Papp studied densities. The least elements
for the first t primes are **OEIS A240620** (34 terms in the entry, b-file
to t=46; crossrefs A240537/A240606/A240619) — the least column below is a
reproduction/control, **not new**, correcting the earlier package's wording
as the EPAD reviewer noted. Counts and largest gaps are the finite content
here.

Novelty check 2026-12-29, before computing and again before publishing:
EPAD #646 (only the author's gtpfsr VERIFIED census to 5·10^6); OEIS
A240620 entry + b-file/Links (least values only) and OEIS term searches for
the count sequences at 5·10^6, 10^8 and 10^10 (no results); Zenodo API
"Erdos 646" (0 records); DataCite query attempted (no usable response);
GitHub repo search (only the author's earlier repo); web/teorth searches
(no count/gap table beyond 5·10^6 located). Negative search only, not a
priority claim. December-2026 claims on neighbouring fronts (#684 extended
to 5·10^7 by Aleznox, #884 records to 10^10 by backlands420) were checked
and not duplicated; #646 had no such extension located.

## Result

For S_t = first t primes, A_t = {n≥2 : v_p(n!) even for all p in S_t}.
Exact for n≤10^10, t=1..25 (`results.json`, `table.txt`): least element
(OEIS control), |A_t∩[2,10^10]|, counts at 5·10^6/10^8/10^9, largest gap
between consecutive elements with endpoints, last element. Headlines:

- |A_15∩[2,10^10]| = 301269 (186 at 5·10^6, reproducing the VERIFIED
  table exactly at the 5·10^6 snapshot for all t≤15); largest A_15 gap
  540242 (2106964615 to 2107504857).
- |A_20| = 9517, largest gap 13732054 (8462527121 to 8476259175).
- |A_25| = 297, largest gap 331950158 (2103918167 to 2435868325),
  last element 9982125121.
- Full list of the 19036 n≤10^10 with L(n)≥19 (L = number of initial even
  parities, capped at 25) in `elements_t19plus.csv`.
- FNV-1a hash of the L(n) byte stream (n=2..10^10): c416639215e38ba2.

Counts are close to 10^10/2^t, as density results suggest; no density is
proved here.

## Method and verification

- `census.c` (fresh code, nice -n 10, checkpoint per 10^7 block with
  atomic rename, resume tested 3·10^7→10^8 reproducing the 10^8 hash):
  segmented division; flip bit i at n iff v_{p_i}(n) odd; scanning in
  order, oddmask gives the parity vector of v_p(n!) since
  v_p(n!)−v_p((n−1)!)=v_p(n). Pilot 10^7 in 0.45 s; 5·10^6 snapshot =
  earlier VERIFIED counts for t≤15; 10^8 counts/hash pinned before the
  full run.
- `verify2.c` (adversarial second implementation, different method):
  enumerates flip positions n=p^e·u (e odd, p∤u) directly, no block
  division; full agreement with census on all 25 rows (least/count/
  max-gap/endpoints/last) and the FNV hash, at 10^8 and at 10^10
  (`verify2.log`).
- `verify.py` (stdlib): direct Legendre parity certifies all 19036 listed
  elements and their exact L, gap endpoints/maxima for t≥19 from the list,
  least values vs OEIS A240620, 5·10^6 counts vs the VERIFIED table,
  brute-force recount to 200000, 5 negative controls rejected.
- Clean-copy `./run.sh` PASS (QUICK=1 runs the 10^8 pilot); SHA256SUMS.

Residual risk: completeness at 10^10 rests on the two C implementations
agreeing in full (different flip constructions, same parity-flip
recurrence, itself certified definitionally by verify.py on the listed
elements and brute range).

## Reproduce

    ./run.sh          # full 10^10 census + verify2 + verify.py
    QUICK=1 ./run.sh  # 10^8 pilot, census vs verify2

## Disclosure

Author / submitter: David Balsa <davidbp87@gmail.com>. Publication
consent: yes. Produced with AI assistance, Muse (Meta) Spark 1.3.
David Balsa authorized this work and did not personally check the
mathematics. Not peer reviewed.
