## Blood worker pool, tsrs 7.1.0, x64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 388.357 | 382.827 | 404.224 | 52.47 | n/a |
| mixed-fast0 | blood-2 | 259.598 | 245.875 | 274.505 | 66.61 | n/a |
| mixed-fast0 | blood-4 | 285.297 | 270.699 | 323.548 | 67.19 | n/a |
| mixed-fast0 | native-1 | 257.779 | 249.836 | 277.408 | 58.08 | n/a |
| mixed-fast0 | native-2 | 172.181 | 150.071 | 203.171 | 58.06 | n/a |
| mixed-fast0 | native-4 | 175.258 | 158.226 | 199.144 | 57.58 | n/a |
| balanced-fast0 | blood-1 | 145.254 | 140.777 | 154.146 | 35.39 | n/a |
| balanced-fast0 | blood-2 | 105.522 | 96.978 | 112.266 | 50.14 | n/a |
| balanced-fast0 | blood-4 | 86.152 | 77.481 | 94.144 | 74.73 | n/a |
| balanced-fast0 | native-1 | 128.682 | 118.987 | 138.519 | 33.70 | n/a |
| balanced-fast0 | native-2 | 77.241 | 70.320 | 84.032 | 36.86 | n/a |
| balanced-fast0 | native-4 | 61.036 | 55.709 | 69.683 | 29.79 | n/a |
| mixed-fast1 | blood-1 | 384.969 | 379.045 | 394.638 | 48.37 | n/a |
| mixed-fast1 | blood-2 | 255.602 | 241.177 | 265.525 | 58.69 | n/a |
| mixed-fast1 | blood-4 | 280.823 | 267.096 | 293.072 | 59.08 | n/a |
| mixed-fast1 | native-1 | 254.648 | 245.189 | 270.463 | 55.91 | n/a |
| mixed-fast1 | native-2 | 168.734 | 148.101 | 206.455 | 55.78 | n/a |
| mixed-fast1 | native-4 | 178.188 | 154.452 | 187.921 | 55.14 | n/a |
| balanced-fast1 | blood-1 | 139.902 | 134.176 | 147.631 | 31.35 | n/a |
| balanced-fast1 | blood-2 | 102.040 | 95.069 | 109.988 | 41.61 | n/a |
| balanced-fast1 | blood-4 | 82.982 | 72.015 | 88.525 | 57.89 | n/a |
| balanced-fast1 | native-1 | 129.775 | 122.519 | 142.186 | 32.69 | n/a |
| balanced-fast1 | native-2 | 75.941 | 68.300 | 86.005 | 32.59 | n/a |
| balanced-fast1 | native-4 | 61.093 | 55.639 | 66.920 | 25.03 | n/a |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.496× | 1.361× | 14.02 |
| balanced-fast0 | 1.377× | 1.686× | 46.43 |
| mixed-fast1 | 1.506× | 1.371× | 14.24 |
| balanced-fast1 | 1.371× | 1.686× | 48.20 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.507× | 1.508× | 1.628× |
| balanced-fast0 | 1.129× | 1.366× | 1.411× |
| mixed-fast1 | 1.512× | 1.515× | 1.576× |
| balanced-fast1 | 1.078× | 1.344× | 1.358× |

Separate Cachegrind runs for the Blood hosts, in millions of instructions.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 2126.96 | 2128.80 | 2129.17 |
| balanced-fast0 | 913.26 | 913.87 | 914.11 |
| mixed-fast1 | 2110.66 | 2112.50 | 2113.42 |
| balanced-fast1 | 934.54 | 935.13 | 935.45 |
