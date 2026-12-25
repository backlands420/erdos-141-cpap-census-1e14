# Erdős #141: exact census of consecutive primes in arithmetic progression up to 10^14

Erdős Problem #141 asks whether, for every k ≥ 3, there are k consecutive primes in arithmetic
progression (a CPAP-k). Examples are known for 3 ≤ k ≤ 10; k ≥ 11, and infinitude for any fixed k, are open.

**Outcome: finite computational partial result.** This does not solve #141. It extends our verified census
to 10^13 (erdosproblemaday.com/submission/jh5dyp, repository backlands420/erdos-141-cpap-census-1e13) by a
factor of 10, to 10^14, and lists every CPAP-6 below 10^14. Earlier censuses: 10^11 (David Balsa,
submission ups66y), 10^9 (July 2026 working report, erdosproblemaday.com/report/141).

## Definitions (unchanged from the 10^13 census)

A CPAP-k *window* is k consecutive primes forming an arithmetic progression (k − 1 equal adjacent gaps), counted
when its last term is ≤ X. A *maximal block* of length k is a maximal equal-gap run of k consecutive primes,
counted at its last term (no block runs across 10^14).

## Result

π(10^14) = 3,204,941,750,802 (sum of the chunk prime counts; equals the known value).

| k | windows ≤ 10^13 | ≤ 2·10^13 | ≤ 5·10^13 | ≤ 10^14 | maximal blocks ≤ 10^14 |
|---|---:|---:|---:|---:|---:|
| 3 | 6,470,105,925 | 12,375,699,062 | 29,212,972,176 | 56,004,962,289 | 52,124,925,498 |
| 4 | 241,128,065 | 451,178,275 | 1,035,499,419 | 1,944,758,064 | 1,926,024,621 |
| 5 | 1,019,741 | 2,001,657 | 4,856,470 | 9,479,337 | 9,028,875 |
| 6 | 24,383 | 47,895 | 115,555 | 225,231 | 225,231 |
| ≥ 7 | 0 | 0 | 0 | 0 | 0 |

- **No CPAP-7 has its last term ≤ 10^14**, so the longest block of consecutive primes in arithmetic progression
  below 10^14 has length 6 (expected: the smallest known CPAP-7 is about 7.1·10^22).
- **All 225,231 CPAP-6 below 10^14** are in `cpap6_list_1e14.txt` (start, common difference); the 200,848 new
  ones (last term in (10^13, 10^14]) are also in `cpap6_1e13_1e14.txt`. Differences: 30 (224,156), 60 (1,071)
  and 90 (4: starts 8,560,443,932,347, 33,434,778,212,569, 65,466,670,446,071, 74,429,358,132,331).
  The first CPAP-6 above 10^13 starts at 10,000,242,463,969; the last below 10^14 at 99,999,880,041,371.
- The blocks follow from the windows: B_k = W_k − 2W_{k+1} + W_{k+2} holds exactly at 10^13 and 10^14.

## Method

`cpap.cpp` (primesieve 12.6), the fixed program of the 10^13 census, run in 180 chunks of 5·10^11 covering
(10^13, 10^14] (`logs/jobs_1e13_1e14.txt`, outputs `logs/c_<hi>.txt`); `logs/` also holds the 0–10^13 chunks
(`f11.txt` and 20 `c_` files). Each chunk is seeded with the 14 primes ≤ lo, so runs crossing a chunk start
are rebuilt; windows are counted once, at their last term. About 3 hours on 4 cores.

## Checks

- **Tiling and totals:** the 201 chunk logs tile [0, 10^14] with no gap or overlap; `agg.py` sums them.
  The prime counts give π(10^13) = 346,065,536,839 and π(10^14) = 3,204,941,750,802, both known values.
- **Every new CPAP-6 rechecked without primesieve:** `check_list/mr6.c` (deterministic Miller–Rabin, 12 bases)
  checks all 200,848 new lines: six primes start + i·d, no prime strictly between consecutive terms, and not
  extendable to seven (previous and next consecutive primes break the progression). 0 failures.
- **Second program:** `own141.cpp` (own segmented sieve, no primesieve, separate run logic) gives identical
  counts to `cpap` on (2.5·10^13, 2.5·10^13+10^10], (5·10^13, 5·10^13+10^10] and (10^14−10^10, 10^14]
  (`spot/`); the CPAP-6 that `cpap` lists in those windows equal the list.
- **Blind reviewer** (a separate Claude instance that saw only the claim, the code and the logs; verdict
  CORRECT, no errors found; its programs are in `check_reviewer/`):
  - checked the tiling, the totals, the identity B_k = W_k − 2W_{k+1} + W_{k+2} in all 201 chunks, and the
    three k = 3 windows that start before their chunk (Miller–Rabin);
  - audited `cpap.cpp` (seeding, counting at the last term, overflow) and found no bug;
  - wrote its own counter `mycount.cpp` (direct gap comparison, no run state) and reproduced the full chunk
    (5.5·10^13, 5.55·10^13] exactly (all counts and the 1,162 CPAP-6), and, with its own sieve and no
    primesieve, four windows of 10^10, one straddling the chunk boundary at 5·10^13;
  - checked all 200,848 new CPAP-6 lines with its own Miller–Rabin (`check6all.c`) and a 2,599-line sample in
    Python (`check6.py`); per-chunk line counts and first starts match the logs in all 180 chunks.
- **Not checked:** the other 179 new chunks were not recomputed by a second program; their k = 3–5 counts rest
  on `cpap.cpp` being correct where tested, on the exact π totals and on the identities above.

This is computational evidence only; it does not settle any case of the problem.

## Reproduce

```
g++ -O3 -march=native -I primesieve/include cpap.cpp primesieve/libprimesieve.a -lpthread -o cpap
cat logs/jobs_1e13_1e14.txt | xargs -P4 -L1 sh -c './cpap $0 $1 > c_$1.txt'
cd logs && python3 ../agg.py && cd ..
gcc -O2 check_list/mr6.c -o mr6 && cat big_*.txt | grep ^CPAP | ./mr6
```

Tools: Claude Opus (Anthropic) wrote and ran the programs. No human check is claimed.

## Second session (independent recheck, 25 Dec 2026)

A third Claude session on another machine re-summed the 201 chunk logs with its own script (tiling with no gap or
overlap; every row of the table above, π(10^13), π(2·10^13), π(5·10^13) and π(10^14) reproduced exactly), and
rechecked 150 random new CPAP-6 lines with its own Miller–Rabin code (six primes, consecutive, not extendable to
seven): 0 failures. It did not rerun any sieve.
