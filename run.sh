#!/bin/sh
# Reproduce: full census to 10^10 (~7 min single thread), second implementation
# full agreement, stdlib verifier. Set QUICK=1 for the 10^8 pilot instead
# (verify.py then fails its N assertion by design; pilot checks are census vs
# verify2 agreement only).
set -e
cd "$(dirname "$0")"
gcc -O3 -o census census.c
gcc -O3 -o verify2 verify2.c
if [ "$QUICK" = "1" ]; then N=100000000; else N=10000000000; fi
nice -n 10 ./census $N
python3 -c "
import json; d=json.load(open('results.json'))
open('table.txt','w').write('\n'.join(f\"{r['t']} {r['least']} {r['count']} {r['max_gap']} {r['gap_start']} {r['gap_end']} {r['last']}\" for r in d['rows'])+'\n')
print('fnv_L', d['fnv_L'])"
nice -n 10 ./verify2 $N table.txt
if [ "$QUICK" != "1" ]; then python3 verify.py; fi
echo "run.sh PASS"
