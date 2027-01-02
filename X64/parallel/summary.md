## Blood worker pool, tsrs 7.1.0, x64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 245.691 | 242.839 | 256.655 | 52.68 | 2109.52 |
| mixed-fast0 | blood-2 | 172.471 | 162.842 | 180.047 | 66.85 | 2110.65 |
| mixed-fast0 | blood-4 | 182.399 | 166.558 | 193.966 | 67.77 | 2111.64 |
| mixed-fast0 | native-1 | 183.712 | 171.175 | 197.362 | 58.13 | 1161.96 |
| mixed-fast0 | native-2 | 115.321 | 103.566 | 132.688 | 57.98 | 1162.05 |
| mixed-fast0 | native-4 | 120.468 | 103.499 | 145.516 | 57.69 | 1162.22 |
| balanced-fast0 | blood-1 | 102.082 | 96.135 | 111.973 | 35.38 | 910.02 |
| balanced-fast0 | blood-2 | 70.426 | 63.870 | 79.019 | 49.89 | 910.51 |
| balanced-fast0 | blood-4 | 58.842 | 50.408 | 63.618 | 74.47 | 910.77 |
| balanced-fast0 | native-1 | 92.294 | 84.066 | 100.773 | 37.15 | 532.67 |
| balanced-fast0 | native-2 | 54.088 | 49.062 | 58.389 | 35.91 | 532.80 |
| balanced-fast0 | native-4 | 44.654 | 37.080 | 47.079 | 36.75 | 532.91 |
| mixed-fast1 | blood-1 | 239.513 | 234.011 | 247.863 | 48.64 | 2093.75 |
| mixed-fast1 | blood-2 | 166.411 | 155.167 | 172.699 | 58.83 | 2094.88 |
| mixed-fast1 | blood-4 | 175.504 | 161.982 | 188.454 | 59.78 | 2095.88 |
| mixed-fast1 | native-1 | 179.372 | 166.370 | 202.901 | 55.91 | 1139.60 |
| mixed-fast1 | native-2 | 113.044 | 103.747 | 127.041 | 55.93 | 1139.71 |
| mixed-fast1 | native-4 | 114.684 | 105.204 | 126.716 | 54.32 | 1139.85 |
| balanced-fast1 | blood-1 | 95.555 | 92.034 | 105.679 | 31.33 | 931.96 |
| balanced-fast1 | blood-2 | 69.153 | 60.924 | 73.337 | 41.82 | 932.44 |
| balanced-fast1 | blood-4 | 53.581 | 45.759 | 59.261 | 58.59 | 932.71 |
| balanced-fast1 | native-1 | 88.521 | 81.358 | 95.895 | 32.84 | 520.99 |
| balanced-fast1 | native-2 | 51.758 | 47.639 | 56.978 | 31.02 | 521.05 |
| balanced-fast1 | native-4 | 40.572 | 37.053 | 44.994 | 25.22 | 521.19 |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.425× | 1.347× | 21.93 |
| balanced-fast0 | 1.450× | 1.735× | 67.98 |
| mixed-fast1 | 1.439× | 1.365× | 22.79 |
| balanced-fast1 | 1.382× | 1.783× | 74.65 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.337× | 1.496× | 1.514× |
| balanced-fast0 | 1.106× | 1.302× | 1.318× |
| mixed-fast1 | 1.335× | 1.472× | 1.530× |
| balanced-fast1 | 1.079× | 1.336× | 1.321× |

Separate Cachegrind runs for the Blood hosts, in millions of instructions.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 2118.47 | 2119.68 | 2120.63 |
| balanced-fast0 | 914.18 | 914.69 | 914.94 |
| mixed-fast1 | 2102.36 | 2103.52 | 2104.71 |
| balanced-fast1 | 935.67 | 936.15 | 936.38 |
