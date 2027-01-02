## Blood worker pool, tsrs 7.1.0, arm64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 187.980 | 186.887 | 189.028 | 50.64 | 1900.82 |
| mixed-fast0 | blood-2 | 120.688 | 118.245 | 126.332 | 64.93 | 1902.03 |
| mixed-fast0 | blood-4 | 119.536 | 114.945 | 126.257 | 65.76 | 1902.98 |
| mixed-fast0 | native-1 | 122.267 | 120.747 | 124.987 | 55.69 | 1068.85 |
| mixed-fast0 | native-2 | 67.013 | 65.981 | 74.186 | 55.69 | 1068.97 |
| mixed-fast0 | native-4 | 68.341 | 65.716 | 75.657 | 46.01 | 1069.13 |
| balanced-fast0 | blood-1 | 78.532 | 77.538 | 80.402 | 33.34 | 837.86 |
| balanced-fast0 | blood-2 | 43.026 | 40.784 | 45.712 | 47.86 | 838.29 |
| balanced-fast0 | blood-4 | 34.391 | 29.668 | 45.350 | 71.31 | 838.55 |
| balanced-fast0 | native-1 | 59.556 | 58.361 | 62.715 | 31.22 | 493.93 |
| balanced-fast0 | native-2 | 31.748 | 30.519 | 42.319 | 27.80 | 494.04 |
| balanced-fast0 | native-4 | 25.716 | 21.565 | 29.007 | 27.76 | 494.15 |
| mixed-fast1 | blood-1 | 186.416 | 185.384 | 187.234 | 46.58 | 1891.24 |
| mixed-fast1 | blood-2 | 118.214 | 113.561 | 123.943 | 56.87 | 1892.45 |
| mixed-fast1 | blood-4 | 117.518 | 112.989 | 129.846 | 57.45 | 1893.40 |
| mixed-fast1 | native-1 | 121.820 | 120.164 | 124.547 | 53.51 | 1052.11 |
| mixed-fast1 | native-2 | 65.855 | 64.431 | 85.518 | 53.51 | 1052.27 |
| mixed-fast1 | native-4 | 67.255 | 64.517 | 79.054 | 43.77 | 1052.43 |
| balanced-fast1 | blood-1 | 76.496 | 75.756 | 78.635 | 29.28 | 862.87 |
| balanced-fast1 | blood-2 | 41.226 | 39.676 | 44.869 | 39.75 | 863.32 |
| balanced-fast1 | blood-4 | 33.101 | 29.227 | 38.532 | 55.42 | 863.55 |
| balanced-fast1 | native-1 | 59.628 | 57.367 | 63.294 | 29.52 | 491.65 |
| balanced-fast1 | native-2 | 32.459 | 29.777 | 38.355 | 23.77 | 491.74 |
| balanced-fast1 | native-4 | 25.779 | 21.183 | 33.188 | 23.45 | 491.83 |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.558× | 1.573× | 33.46 |
| balanced-fast0 | 1.825× | 2.284× | 116.31 |
| mixed-fast1 | 1.577× | 1.586× | 34.04 |
| balanced-fast1 | 1.856× | 2.311× | 120.84 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.537× | 1.801× | 1.749× |
| balanced-fast0 | 1.319× | 1.355× | 1.337× |
| mixed-fast1 | 1.530× | 1.795× | 1.747× |
| balanced-fast1 | 1.283× | 1.270× | 1.284× |
