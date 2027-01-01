## Blood worker pool, tsrs 7.1.0, x64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 309.098 | 303.456 | 319.075 | 52.43 | n/a |
| mixed-fast0 | blood-2 | 214.240 | 195.530 | 221.321 | 66.46 | n/a |
| mixed-fast0 | blood-4 | 233.844 | 216.619 | 252.441 | 67.18 | n/a |
| mixed-fast0 | native-1 | 231.486 | 220.634 | 251.410 | 58.11 | n/a |
| mixed-fast0 | native-2 | 159.784 | 132.200 | 180.905 | 58.10 | n/a |
| mixed-fast0 | native-4 | 156.164 | 134.211 | 168.032 | 55.76 | n/a |
| balanced-fast0 | blood-1 | 126.068 | 121.085 | 138.498 | 35.35 | n/a |
| balanced-fast0 | blood-2 | 95.952 | 84.301 | 105.337 | 49.94 | n/a |
| balanced-fast0 | blood-4 | 79.424 | 72.249 | 83.453 | 74.07 | n/a |
| balanced-fast0 | native-1 | 124.466 | 112.213 | 131.070 | 37.15 | n/a |
| balanced-fast0 | native-2 | 73.438 | 67.710 | 78.419 | 36.69 | n/a |
| balanced-fast0 | native-4 | 58.702 | 53.985 | 64.825 | 36.92 | n/a |
| mixed-fast1 | blood-1 | 304.762 | 300.862 | 315.641 | 48.40 | n/a |
| mixed-fast1 | blood-2 | 210.617 | 195.506 | 220.905 | 58.47 | n/a |
| mixed-fast1 | blood-4 | 230.160 | 212.833 | 245.380 | 59.29 | n/a |
| mixed-fast1 | native-1 | 230.401 | 215.895 | 246.853 | 55.96 | n/a |
| mixed-fast1 | native-2 | 149.990 | 130.402 | 177.691 | 55.87 | n/a |
| mixed-fast1 | native-4 | 152.114 | 135.311 | 169.927 | 54.17 | n/a |
| balanced-fast1 | blood-1 | 121.417 | 116.231 | 131.751 | 31.33 | n/a |
| balanced-fast1 | blood-2 | 91.877 | 80.580 | 101.538 | 42.00 | n/a |
| balanced-fast1 | blood-4 | 74.202 | 68.569 | 80.971 | 56.68 | n/a |
| balanced-fast1 | native-1 | 120.803 | 111.830 | 133.779 | 32.82 | n/a |
| balanced-fast1 | native-2 | 71.873 | 63.181 | 81.167 | 32.46 | n/a |
| balanced-fast1 | native-4 | 55.579 | 48.765 | 60.575 | 32.49 | n/a |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.443× | 1.322× | 17.11 |
| balanced-fast0 | 1.314× | 1.587× | 50.36 |
| mixed-fast1 | 1.447× | 1.324× | 17.38 |
| balanced-fast1 | 1.322× | 1.636× | 53.91 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.335× | 1.341× | 1.497× |
| balanced-fast0 | 1.013× | 1.307× | 1.353× |
| mixed-fast1 | 1.323× | 1.404× | 1.513× |
| balanced-fast1 | 1.005× | 1.278× | 1.335× |

Separate Cachegrind runs for the Blood hosts, in millions of instructions.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 2127.11 | 2129.05 | 2129.91 |
| balanced-fast0 | 913.59 | 914.14 | 914.47 |
| mixed-fast1 | 2110.89 | 2112.97 | 2113.55 |
| balanced-fast1 | 934.93 | 935.52 | 935.78 |
