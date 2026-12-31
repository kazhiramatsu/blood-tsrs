## Blood worker pool, tsrs 7.1.0, arm64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 316.244 | 308.263 | 324.637 | 50.44 | 1908.10 |
| mixed-fast0 | blood-2 | 193.032 | 188.153 | 197.964 | 64.85 | 1909.99 |
| mixed-fast0 | blood-4 | 201.253 | 189.077 | 210.494 | 66.14 | 1910.37 |
| mixed-fast0 | native-1 | 205.862 | 198.625 | 215.333 | 55.69 | 1068.79 |
| mixed-fast0 | native-2 | 118.103 | 114.982 | 139.814 | 55.68 | 1068.98 |
| mixed-fast0 | native-4 | 119.813 | 113.548 | 127.176 | 54.87 | 1069.12 |
| balanced-fast0 | blood-1 | 121.597 | 119.170 | 126.916 | 33.36 | 836.97 |
| balanced-fast0 | blood-2 | 66.883 | 66.054 | 71.026 | 47.99 | 837.45 |
| balanced-fast0 | blood-4 | 51.517 | 42.125 | 54.872 | 72.12 | 837.71 |
| balanced-fast0 | native-1 | 92.099 | 90.353 | 97.676 | 33.78 | 493.90 |
| balanced-fast0 | native-2 | 48.504 | 46.459 | 54.737 | 33.79 | 494.03 |
| balanced-fast0 | native-4 | 38.759 | 35.953 | 42.954 | 33.58 | 494.14 |
| mixed-fast1 | blood-1 | 307.882 | 302.154 | 316.263 | 46.35 | 1899.10 |
| mixed-fast1 | blood-2 | 189.641 | 183.520 | 196.024 | 56.74 | 1900.99 |
| mixed-fast1 | blood-4 | 192.794 | 185.830 | 205.512 | 57.67 | 1901.37 |
| mixed-fast1 | native-1 | 201.417 | 197.429 | 206.481 | 53.51 | 1052.07 |
| mixed-fast1 | native-2 | 112.674 | 108.054 | 121.789 | 53.51 | 1052.23 |
| mixed-fast1 | native-4 | 119.558 | 111.917 | 140.995 | 53.23 | 1052.38 |
| balanced-fast1 | blood-1 | 116.545 | 114.517 | 119.918 | 29.30 | 862.87 |
| balanced-fast1 | blood-2 | 63.653 | 61.155 | 65.891 | 39.80 | 863.35 |
| balanced-fast1 | blood-4 | 49.548 | 42.458 | 54.202 | 55.57 | 863.61 |
| balanced-fast1 | native-1 | 91.508 | 87.126 | 95.485 | 29.58 | 491.57 |
| balanced-fast1 | native-2 | 47.891 | 44.313 | 54.989 | 29.36 | 491.68 |
| balanced-fast1 | native-4 | 38.677 | 35.358 | 48.457 | 29.41 | 491.84 |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.638× | 1.571× | 19.88 |
| balanced-fast0 | 1.818× | 2.360× | 77.64 |
| mixed-fast1 | 1.623× | 1.597× | 20.75 |
| balanced-fast1 | 1.831× | 2.352× | 80.73 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.536× | 1.634× | 1.680× |
| balanced-fast0 | 1.320× | 1.379× | 1.329× |
| mixed-fast1 | 1.529× | 1.683× | 1.613× |
| balanced-fast1 | 1.274× | 1.329× | 1.281× |
