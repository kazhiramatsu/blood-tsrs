## Blood worker pool, tsrs 7.1.0, x64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 237.915 | 231.184 | 243.369 | 52.44 | 2118.41 |
| mixed-fast0 | blood-2 | 164.540 | 148.259 | 173.560 | 66.57 | 2120.19 |
| mixed-fast0 | blood-4 | 175.616 | 160.138 | 187.872 | 67.42 | 2120.62 |
| mixed-fast0 | native-1 | 173.208 | 158.243 | 191.541 | 58.14 | 1161.99 |
| mixed-fast0 | native-2 | 110.955 | 99.944 | 127.102 | 58.06 | 1162.06 |
| mixed-fast0 | native-4 | 111.830 | 100.695 | 125.333 | 55.69 | 1162.22 |
| balanced-fast0 | blood-1 | 97.443 | 94.596 | 106.438 | 35.34 | 908.94 |
| balanced-fast0 | blood-2 | 69.986 | 61.469 | 73.336 | 49.73 | 909.47 |
| balanced-fast0 | blood-4 | 56.297 | 50.593 | 61.645 | 74.27 | 909.75 |
| balanced-fast0 | native-1 | 91.685 | 83.493 | 98.915 | 31.54 | 532.66 |
| balanced-fast0 | native-2 | 52.458 | 47.496 | 57.267 | 36.96 | 532.79 |
| balanced-fast0 | native-4 | 42.578 | 37.768 | 45.394 | 29.63 | 532.91 |
| mixed-fast1 | blood-1 | 232.445 | 227.679 | 241.888 | 48.36 | 2102.43 |
| mixed-fast1 | blood-2 | 157.797 | 142.810 | 164.731 | 58.42 | 2104.21 |
| mixed-fast1 | blood-4 | 172.043 | 158.784 | 181.968 | 59.33 | 2104.64 |
| mixed-fast1 | native-1 | 169.319 | 160.726 | 185.678 | 55.91 | 1139.60 |
| mixed-fast1 | native-2 | 111.487 | 97.891 | 124.017 | 55.80 | 1139.71 |
| mixed-fast1 | native-4 | 110.914 | 96.267 | 125.295 | 53.57 | 1139.88 |
| balanced-fast1 | blood-1 | 96.436 | 92.917 | 104.734 | 31.33 | 930.68 |
| balanced-fast1 | blood-2 | 68.424 | 60.949 | 73.153 | 41.67 | 931.21 |
| balanced-fast1 | blood-4 | 54.710 | 48.554 | 59.596 | 58.04 | 931.48 |
| balanced-fast1 | native-1 | 89.604 | 78.433 | 98.253 | 32.84 | 520.97 |
| balanced-fast1 | native-2 | 52.075 | 48.056 | 56.402 | 32.48 | 521.10 |
| balanced-fast1 | native-4 | 40.782 | 36.067 | 44.310 | 27.19 | 521.16 |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.446× | 1.355× | 22.78 |
| balanced-fast0 | 1.392× | 1.731× | 71.05 |
| mixed-fast1 | 1.473× | 1.351× | 23.25 |
| balanced-fast1 | 1.409× | 1.763× | 73.11 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.374× | 1.483× | 1.570× |
| balanced-fast0 | 1.063× | 1.334× | 1.322× |
| mixed-fast1 | 1.373× | 1.415× | 1.551× |
| balanced-fast1 | 1.076× | 1.314× | 1.342× |

Separate Cachegrind runs for the Blood hosts, in millions of instructions.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 2127.63 | 2129.51 | 2130.13 |
| balanced-fast0 | 913.12 | 913.69 | 913.98 |
| mixed-fast1 | 2111.31 | 2113.19 | 2113.81 |
| balanced-fast1 | 934.40 | 934.99 | 935.30 |
