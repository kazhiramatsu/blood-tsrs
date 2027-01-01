## Blood worker pool, tsrs 7.1.0, x64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 236.317 | 232.350 | 243.783 | 52.45 | 2118.41 |
| mixed-fast0 | blood-2 | 161.551 | 150.405 | 172.312 | 66.56 | 2120.19 |
| mixed-fast0 | blood-4 | 175.822 | 164.921 | 189.080 | 67.22 | 2120.62 |
| mixed-fast0 | native-1 | 172.652 | 162.030 | 185.645 | 58.13 | 1161.96 |
| mixed-fast0 | native-2 | 112.138 | 100.336 | 132.834 | 58.03 | 1162.10 |
| mixed-fast0 | native-4 | 112.505 | 100.818 | 121.866 | 55.75 | 1162.21 |
| balanced-fast0 | blood-1 | 96.930 | 91.643 | 108.619 | 35.39 | 908.94 |
| balanced-fast0 | blood-2 | 69.753 | 61.320 | 73.284 | 49.75 | 909.47 |
| balanced-fast0 | blood-4 | 54.633 | 48.701 | 60.440 | 75.11 | 909.75 |
| balanced-fast0 | native-1 | 89.409 | 85.126 | 97.654 | 33.21 | 532.65 |
| balanced-fast0 | native-2 | 52.934 | 45.724 | 55.626 | 36.67 | 532.77 |
| balanced-fast0 | native-4 | 41.850 | 37.936 | 45.783 | 29.61 | 532.86 |
| mixed-fast1 | blood-1 | 230.455 | 227.359 | 238.109 | 48.39 | 2102.43 |
| mixed-fast1 | blood-2 | 155.802 | 144.612 | 167.187 | 58.51 | 2104.21 |
| mixed-fast1 | blood-4 | 171.639 | 157.548 | 180.824 | 59.39 | 2104.63 |
| mixed-fast1 | native-1 | 167.545 | 158.101 | 189.834 | 55.91 | 1139.63 |
| mixed-fast1 | native-2 | 109.925 | 93.734 | 122.733 | 55.90 | 1139.69 |
| mixed-fast1 | native-4 | 111.435 | 97.938 | 124.076 | 53.43 | 1139.90 |
| balanced-fast1 | blood-1 | 92.410 | 89.061 | 105.241 | 31.35 | 930.68 |
| balanced-fast1 | blood-2 | 64.782 | 57.392 | 69.078 | 41.64 | 931.21 |
| balanced-fast1 | blood-4 | 51.165 | 46.751 | 56.480 | 58.20 | 931.47 |
| balanced-fast1 | native-1 | 83.921 | 76.111 | 92.728 | 32.71 | 520.98 |
| balanced-fast1 | native-2 | 49.306 | 44.426 | 53.687 | 31.35 | 521.05 |
| balanced-fast1 | native-4 | 39.036 | 35.188 | 43.663 | 25.16 | 521.18 |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.463× | 1.344× | 22.75 |
| balanced-fast0 | 1.390× | 1.774× | 73.22 |
| mixed-fast1 | 1.479× | 1.343× | 23.30 |
| balanced-fast1 | 1.426× | 1.806× | 78.18 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.369× | 1.441× | 1.563× |
| balanced-fast0 | 1.084× | 1.318× | 1.305× |
| mixed-fast1 | 1.375× | 1.417× | 1.540× |
| balanced-fast1 | 1.101× | 1.314× | 1.311× |

Separate Cachegrind runs for the Blood hosts, in millions of instructions.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 2127.63 | 2129.51 | 2130.18 |
| balanced-fast0 | 913.12 | 913.71 | 913.92 |
| mixed-fast1 | 2111.31 | 2113.21 | 2113.88 |
| balanced-fast1 | 934.40 | 934.90 | 935.17 |
