## Blood worker pool, tsrs 7.1.0, arm64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 305.568 | 301.428 | 311.123 | 50.51 | 1909.20 |
| mixed-fast0 | blood-2 | 186.215 | 182.783 | 191.882 | 64.77 | 1911.10 |
| mixed-fast0 | blood-4 | 192.405 | 183.916 | 203.239 | 65.70 | 1911.48 |
| mixed-fast0 | native-1 | 201.695 | 198.712 | 206.885 | 55.69 | 1068.77 |
| mixed-fast0 | native-2 | 114.005 | 109.019 | 128.914 | 55.61 | 1068.98 |
| mixed-fast0 | native-4 | 120.577 | 113.505 | 133.641 | 52.43 | 1069.08 |
| balanced-fast0 | blood-1 | 120.588 | 119.454 | 122.444 | 33.43 | 838.41 |
| balanced-fast0 | blood-2 | 66.181 | 63.959 | 68.283 | 47.95 | 838.89 |
| balanced-fast0 | blood-4 | 50.379 | 44.065 | 55.234 | 72.55 | 839.15 |
| balanced-fast0 | native-1 | 92.568 | 91.130 | 95.662 | 33.78 | 493.85 |
| balanced-fast0 | native-2 | 48.592 | 46.210 | 59.036 | 33.78 | 493.99 |
| balanced-fast0 | native-4 | 38.832 | 34.010 | 49.332 | 27.77 | 494.18 |
| mixed-fast1 | blood-1 | 302.897 | 298.016 | 310.683 | 46.42 | 1899.94 |
| mixed-fast1 | blood-2 | 183.806 | 180.532 | 191.581 | 56.67 | 1901.84 |
| mixed-fast1 | blood-4 | 191.753 | 179.030 | 199.995 | 57.57 | 1902.22 |
| mixed-fast1 | native-1 | 199.848 | 196.509 | 204.029 | 53.51 | 1052.05 |
| mixed-fast1 | native-2 | 112.701 | 107.151 | 116.010 | 53.45 | 1052.26 |
| mixed-fast1 | native-4 | 117.814 | 111.716 | 123.613 | 52.64 | 1052.37 |
| balanced-fast1 | blood-1 | 116.126 | 114.409 | 118.311 | 29.33 | 864.20 |
| balanced-fast1 | blood-2 | 62.952 | 60.362 | 74.329 | 39.71 | 864.70 |
| balanced-fast1 | blood-4 | 49.336 | 45.065 | 55.861 | 54.92 | 864.95 |
| balanced-fast1 | native-1 | 93.337 | 89.675 | 99.317 | 28.93 | 491.53 |
| balanced-fast1 | native-2 | 49.101 | 45.647 | 54.176 | 29.50 | 491.71 |
| balanced-fast1 | native-4 | 39.480 | 34.288 | 45.973 | 23.43 | 491.84 |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.641× | 1.588× | 20.79 |
| balanced-fast0 | 1.822× | 2.394× | 79.40 |
| mixed-fast1 | 1.648× | 1.580× | 20.86 |
| balanced-fast1 | 1.845× | 2.354× | 81.08 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.515× | 1.633× | 1.596× |
| balanced-fast0 | 1.303× | 1.362× | 1.297× |
| mixed-fast1 | 1.516× | 1.631× | 1.628× |
| balanced-fast1 | 1.244× | 1.282× | 1.250× |
