## Blood worker pool, tsrs 7.1.0, arm64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 317.883 | 313.150 | 323.859 | 50.50 | 1909.20 |
| mixed-fast0 | blood-2 | 191.778 | 189.461 | 200.005 | 64.81 | 1911.10 |
| mixed-fast0 | blood-4 | 196.840 | 189.347 | 208.355 | 66.16 | 1911.48 |
| mixed-fast0 | native-1 | 209.132 | 201.917 | 217.450 | 55.69 | 1068.78 |
| mixed-fast0 | native-2 | 117.902 | 115.339 | 131.501 | 55.66 | 1068.95 |
| mixed-fast0 | native-4 | 123.236 | 115.747 | 134.697 | 53.64 | 1069.11 |
| balanced-fast0 | blood-1 | 122.236 | 117.913 | 125.944 | 33.43 | 838.41 |
| balanced-fast0 | blood-2 | 67.061 | 65.077 | 68.685 | 48.00 | 838.89 |
| balanced-fast0 | blood-4 | 51.396 | 46.532 | 56.846 | 71.49 | 839.15 |
| balanced-fast0 | native-1 | 95.609 | 91.451 | 99.103 | 27.74 | 493.89 |
| balanced-fast0 | native-2 | 50.742 | 47.691 | 68.148 | 33.78 | 494.01 |
| balanced-fast0 | native-4 | 39.330 | 35.587 | 42.757 | 30.73 | 494.16 |
| mixed-fast1 | blood-1 | 315.192 | 309.326 | 322.597 | 46.42 | 1899.94 |
| mixed-fast1 | blood-2 | 190.414 | 187.656 | 202.317 | 56.70 | 1901.84 |
| mixed-fast1 | blood-4 | 197.301 | 189.369 | 208.625 | 57.60 | 1902.22 |
| mixed-fast1 | native-1 | 207.013 | 201.208 | 217.612 | 53.51 | 1052.04 |
| mixed-fast1 | native-2 | 115.721 | 113.041 | 122.433 | 53.48 | 1052.22 |
| mixed-fast1 | native-4 | 119.213 | 111.592 | 133.277 | 51.54 | 1052.38 |
| balanced-fast1 | blood-1 | 118.062 | 116.474 | 120.190 | 29.37 | 864.20 |
| balanced-fast1 | blood-2 | 63.548 | 61.852 | 66.790 | 39.75 | 864.69 |
| balanced-fast1 | blood-4 | 49.968 | 43.555 | 55.642 | 55.53 | 864.94 |
| balanced-fast1 | native-1 | 93.423 | 89.882 | 98.168 | 27.57 | 491.54 |
| balanced-fast1 | native-2 | 49.792 | 47.216 | 52.775 | 29.45 | 491.67 |
| balanced-fast1 | native-4 | 38.825 | 33.634 | 45.226 | 23.44 | 491.83 |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.658× | 1.615× | 20.32 |
| balanced-fast0 | 1.823× | 2.378× | 77.83 |
| mixed-fast1 | 1.655× | 1.598× | 20.27 |
| balanced-fast1 | 1.858× | 2.363× | 80.05 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.520× | 1.627× | 1.597× |
| balanced-fast0 | 1.278× | 1.322× | 1.307× |
| mixed-fast1 | 1.523× | 1.645× | 1.655× |
| balanced-fast1 | 1.264× | 1.276× | 1.287× |
