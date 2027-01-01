## Blood worker pool, tsrs 7.1.0, arm64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 308.730 | 304.593 | 334.888 | 50.50 | 1909.20 |
| mixed-fast0 | blood-2 | 189.265 | 185.413 | 204.989 | 64.75 | 1911.10 |
| mixed-fast0 | blood-4 | 196.016 | 187.684 | 205.676 | 65.77 | 1911.48 |
| mixed-fast0 | native-1 | 202.402 | 198.148 | 208.105 | 55.69 | 1068.79 |
| mixed-fast0 | native-2 | 115.788 | 112.086 | 126.591 | 55.61 | 1069.00 |
| mixed-fast0 | native-4 | 120.695 | 113.107 | 132.279 | 52.39 | 1069.12 |
| balanced-fast0 | blood-1 | 120.947 | 119.017 | 123.901 | 33.43 | 838.41 |
| balanced-fast0 | blood-2 | 66.324 | 64.169 | 67.723 | 47.97 | 838.89 |
| balanced-fast0 | blood-4 | 51.728 | 48.829 | 59.551 | 71.83 | 839.15 |
| balanced-fast0 | native-1 | 93.230 | 89.473 | 99.460 | 33.91 | 493.85 |
| balanced-fast0 | native-2 | 49.701 | 46.484 | 58.774 | 30.76 | 494.03 |
| balanced-fast0 | native-4 | 38.566 | 34.452 | 45.019 | 27.78 | 494.17 |
| mixed-fast1 | blood-1 | 304.265 | 301.731 | 334.684 | 46.42 | 1899.94 |
| mixed-fast1 | blood-2 | 184.545 | 181.600 | 196.798 | 56.68 | 1901.84 |
| mixed-fast1 | blood-4 | 192.811 | 182.920 | 206.564 | 57.37 | 1902.22 |
| mixed-fast1 | native-1 | 201.365 | 197.196 | 207.257 | 53.51 | 1052.06 |
| mixed-fast1 | native-2 | 112.067 | 108.954 | 144.248 | 53.47 | 1052.25 |
| mixed-fast1 | native-4 | 116.666 | 111.143 | 132.269 | 52.78 | 1052.36 |
| balanced-fast1 | blood-1 | 117.053 | 115.350 | 118.885 | 29.31 | 864.20 |
| balanced-fast1 | blood-2 | 63.367 | 61.476 | 66.384 | 39.81 | 864.69 |
| balanced-fast1 | blood-4 | 50.868 | 46.490 | 58.064 | 54.32 | 864.94 |
| balanced-fast1 | native-1 | 93.279 | 90.807 | 98.810 | 27.51 | 491.54 |
| balanced-fast1 | native-2 | 48.564 | 45.887 | 53.219 | 28.96 | 491.67 |
| balanced-fast1 | native-4 | 38.648 | 35.655 | 43.963 | 23.47 | 491.85 |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.631× | 1.575× | 20.41 |
| balanced-fast0 | 1.824× | 2.338× | 77.33 |
| mixed-fast1 | 1.649× | 1.578× | 20.75 |
| balanced-fast1 | 1.847× | 2.301× | 78.64 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.525× | 1.635× | 1.624× |
| balanced-fast0 | 1.297× | 1.334× | 1.341× |
| mixed-fast1 | 1.511× | 1.647× | 1.653× |
| balanced-fast1 | 1.255× | 1.305× | 1.316× |
