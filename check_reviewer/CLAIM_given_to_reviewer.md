Claim (Erdős #141 context): exhaustive census of runs of consecutive primes in arithmetic progression (CPAP-k),
counted by last term <= X, for X = 10^14:
windows (k consecutive primes in AP, overlapping allowed): k=3: 56,004,962,289; k=4: 1,944,758,064; k=5: 9,479,337;
k=6: 225,231; k=7: 0.  Maximal blocks of length exactly k: 52,124,925,498 / 1,926,024,621 / 9,028,875 / 225,231.
pi(10^14) = 3,204,941,750,802 (sum of chunk prime counts).
Already verified before (not to re-check): the same census to 10^13 (6,470,105,925 / 241,128,065 / 1,019,741 / 24,383 windows).
New part: (10^13, 10^14], computed by cpap.cpp (primesieve 12.6) in 180 chunks of 5*10^11 (logs/c_<hi>.txt; lo/hi/prime count,
then per k: windows, blocks, first). The CPAP-6 starts with last term in (10^13,10^14] are in cpap6_1e13_1e14.txt ("start d"), 200,848 lines.
logs/ also holds the earlier chunks f11.txt (0..1e11) and c_ files to 1e13.
