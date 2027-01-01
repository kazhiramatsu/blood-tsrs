## Blood worker pool, tsrs 7.1.0, x64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 262.192 | 230.248 | 316.474 | 52.40 | n/a |
| mixed-fast0 | blood-2 | 164.062 | 148.873 | 180.855 | 66.40 | n/a |
| mixed-fast0 | blood-4 | 181.522 | 166.502 | 196.346 | 67.16 | n/a |
| mixed-fast0 | native-1 | 192.246 | 162.635 | 215.985 | 58.11 | n/a |
| mixed-fast0 | native-2 | 114.807 | 96.369 | 149.384 | 57.82 | n/a |
| mixed-fast0 | native-4 | 118.445 | 95.823 | 135.029 | 57.43 | n/a |
| balanced-fast0 | blood-1 | 105.935 | 93.232 | 124.473 | 35.36 | n/a |
| balanced-fast0 | blood-2 | 69.546 | 62.478 | 98.178 | 49.91 | n/a |
| balanced-fast0 | blood-4 | 58.645 | 48.560 | 64.632 | 75.44 | n/a |
| balanced-fast0 | native-1 | 93.752 | 84.105 | 111.458 | 37.21 | n/a |
| balanced-fast0 | native-2 | 53.952 | 48.636 | 69.265 | 36.96 | n/a |
| balanced-fast0 | native-4 | 44.106 | 39.881 | 53.621 | 37.07 | n/a |
| mixed-fast1 | blood-1 | 244.837 | 215.350 | 269.737 | 48.39 | n/a |
| mixed-fast1 | blood-2 | 157.928 | 144.330 | 177.384 | 58.37 | n/a |
| mixed-fast1 | blood-4 | 169.133 | 154.472 | 185.500 | 59.30 | n/a |
| mixed-fast1 | native-1 | 188.232 | 161.101 | 211.600 | 55.91 | n/a |
| mixed-fast1 | native-2 | 117.414 | 94.665 | 137.399 | 55.72 | n/a |
| mixed-fast1 | native-4 | 117.897 | 93.468 | 134.486 | 55.33 | n/a |
| balanced-fast1 | blood-1 | 89.618 | 86.211 | 138.272 | 31.30 | n/a |
| balanced-fast1 | blood-2 | 62.823 | 57.286 | 65.575 | 42.00 | n/a |
| balanced-fast1 | blood-4 | 49.618 | 40.934 | 53.689 | 58.82 | n/a |
| balanced-fast1 | native-1 | 84.805 | 78.384 | 95.943 | 32.91 | n/a |
| balanced-fast1 | native-2 | 49.217 | 41.725 | 57.810 | 32.54 | n/a |
| balanced-fast1 | native-4 | 38.103 | 35.359 | 42.384 | 31.59 | n/a |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.598× | 1.444× | 22.04 |
| balanced-fast0 | 1.523× | 1.806× | 68.21 |
| mixed-fast1 | 1.550× | 1.448× | 23.65 |
| balanced-fast1 | 1.427× | 1.806× | 80.62 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.364× | 1.429× | 1.533× |
| balanced-fast0 | 1.130× | 1.289× | 1.330× |
| mixed-fast1 | 1.301× | 1.345× | 1.435× |
| balanced-fast1 | 1.057× | 1.276× | 1.302× |

Separate Cachegrind runs for the Blood hosts, in millions of instructions.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 2127.50 | 2129.42 | 2129.72 |
| balanced-fast0 | 913.43 | 913.99 | 914.36 |
| mixed-fast1 | 2111.32 | 2113.16 | 2114.08 |
| balanced-fast1 | 934.91 | 935.47 | 935.84 |
