## Blood worker pool, tsrs 7.1.0, arm64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 300.462 | 292.367 | 303.526 | 50.50 | 1909.53 |
| mixed-fast0 | blood-2 | 182.538 | 177.908 | 187.214 | 64.71 | 1911.42 |
| mixed-fast0 | blood-4 | 188.362 | 180.832 | 199.527 | 65.75 | 1911.81 |
| mixed-fast0 | native-1 | 195.541 | 189.765 | 199.883 | 55.69 | 1068.78 |
| mixed-fast0 | native-2 | 111.136 | 108.368 | 114.459 | 55.68 | 1068.95 |
| mixed-fast0 | native-4 | 116.974 | 108.974 | 128.946 | 54.88 | 1069.12 |
| balanced-fast0 | blood-1 | 115.782 | 114.411 | 120.292 | 33.30 | 838.54 |
| balanced-fast0 | blood-2 | 63.577 | 61.287 | 67.009 | 47.81 | 839.04 |
| balanced-fast0 | blood-4 | 49.367 | 41.091 | 54.381 | 72.91 | 839.28 |
| balanced-fast0 | native-1 | 87.512 | 84.896 | 91.387 | 30.64 | 493.90 |
| balanced-fast0 | native-2 | 46.241 | 44.433 | 64.336 | 33.75 | 494.06 |
| balanced-fast0 | native-4 | 37.269 | 32.890 | 47.097 | 30.71 | 494.16 |
| mixed-fast1 | blood-1 | 296.822 | 291.388 | 316.240 | 46.42 | 1899.97 |
| mixed-fast1 | blood-2 | 178.504 | 175.224 | 189.108 | 56.61 | 1901.86 |
| mixed-fast1 | blood-4 | 186.293 | 177.167 | 196.341 | 57.63 | 1902.25 |
| mixed-fast1 | native-1 | 194.674 | 188.996 | 198.575 | 53.52 | 1052.08 |
| mixed-fast1 | native-2 | 107.625 | 104.471 | 116.568 | 53.51 | 1052.27 |
| mixed-fast1 | native-4 | 112.141 | 104.975 | 124.775 | 53.35 | 1052.40 |
| balanced-fast1 | blood-1 | 112.496 | 110.636 | 114.515 | 29.36 | 863.56 |
| balanced-fast1 | blood-2 | 60.517 | 59.290 | 63.294 | 39.79 | 864.06 |
| balanced-fast1 | blood-4 | 47.160 | 40.917 | 51.081 | 56.35 | 864.30 |
| balanced-fast1 | native-1 | 88.533 | 85.019 | 93.152 | 25.86 | 491.60 |
| balanced-fast1 | native-2 | 46.322 | 44.197 | 53.754 | 29.42 | 491.71 |
| balanced-fast1 | native-4 | 36.247 | 33.523 | 50.760 | 23.43 | 491.84 |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.646× | 1.595× | 21.24 |
| balanced-fast0 | 1.821× | 2.345× | 81.03 |
| mixed-fast1 | 1.663× | 1.593× | 21.47 |
| balanced-fast1 | 1.859× | 2.385× | 84.82 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.537× | 1.642× | 1.610× |
| balanced-fast0 | 1.323× | 1.375× | 1.325× |
| mixed-fast1 | 1.525× | 1.659× | 1.661× |
| balanced-fast1 | 1.271× | 1.306× | 1.301× |
