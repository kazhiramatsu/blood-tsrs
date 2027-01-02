## Blood worker pool, tsrs 7.1.0, x64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 303.785 | 299.134 | 313.710 | 52.73 | n/a |
| mixed-fast0 | blood-2 | 208.506 | 201.130 | 217.439 | 66.68 | n/a |
| mixed-fast0 | blood-4 | 219.191 | 206.152 | 229.597 | 67.45 | n/a |
| mixed-fast0 | native-1 | 209.336 | 198.132 | 249.970 | 58.12 | n/a |
| mixed-fast0 | native-2 | 135.655 | 116.387 | 155.484 | 57.44 | n/a |
| mixed-fast0 | native-4 | 135.623 | 125.477 | 151.144 | 57.79 | n/a |
| balanced-fast0 | blood-1 | 122.181 | 118.491 | 130.539 | 35.40 | n/a |
| balanced-fast0 | blood-2 | 87.527 | 81.561 | 130.600 | 50.17 | n/a |
| balanced-fast0 | blood-4 | 70.106 | 61.621 | 78.029 | 75.26 | n/a |
| balanced-fast0 | native-1 | 105.170 | 98.353 | 123.552 | 37.18 | n/a |
| balanced-fast0 | native-2 | 62.391 | 58.745 | 70.844 | 36.82 | n/a |
| balanced-fast0 | native-4 | 49.551 | 46.183 | 52.260 | 37.01 | n/a |
| mixed-fast1 | blood-1 | 296.957 | 290.380 | 333.024 | 48.65 | n/a |
| mixed-fast1 | blood-2 | 201.920 | 189.883 | 212.746 | 58.63 | n/a |
| mixed-fast1 | blood-4 | 214.815 | 203.988 | 252.328 | 59.37 | n/a |
| mixed-fast1 | native-1 | 206.367 | 196.451 | 238.359 | 55.92 | n/a |
| mixed-fast1 | native-2 | 131.448 | 115.422 | 156.895 | 53.48 | n/a |
| mixed-fast1 | native-4 | 135.668 | 121.463 | 165.667 | 55.25 | n/a |
| balanced-fast1 | blood-1 | 114.220 | 110.592 | 122.037 | 31.33 | n/a |
| balanced-fast1 | blood-2 | 79.167 | 71.372 | 89.221 | 41.87 | n/a |
| balanced-fast1 | blood-4 | 63.546 | 55.875 | 66.460 | 59.14 | n/a |
| balanced-fast1 | native-1 | 102.559 | 95.042 | 124.621 | 32.87 | n/a |
| balanced-fast1 | native-2 | 59.392 | 54.504 | 69.610 | 32.60 | n/a |
| balanced-fast1 | native-4 | 46.660 | 42.237 | 55.972 | 32.74 | n/a |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.457× | 1.386× | 18.25 |
| balanced-fast0 | 1.396× | 1.743× | 57.06 |
| mixed-fast1 | 1.471× | 1.382× | 18.62 |
| balanced-fast1 | 1.443× | 1.797× | 62.95 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.451× | 1.537× | 1.616× |
| balanced-fast0 | 1.162× | 1.403× | 1.415× |
| mixed-fast1 | 1.439× | 1.536× | 1.583× |
| balanced-fast1 | 1.114× | 1.333× | 1.362× |

Separate Cachegrind runs for the Blood hosts, in millions of instructions.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 2116.68 | 2117.82 | 2119.11 |
| balanced-fast0 | 911.73 | 912.24 | 912.49 |
| mixed-fast1 | 2100.69 | 2101.84 | 2103.04 |
| balanced-fast1 | 933.66 | 934.18 | 934.43 |
