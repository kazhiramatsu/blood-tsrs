## Blood worker pool, tsrs 7.1.0, arm64, 24 runs per width

Both sides start one Blood scheduler per batch. Mixed checks the date-fns locales index, date-fns, TSDoc and jsonc-parser. Balanced checks four separate date-fns entry points (de, en-US, fr, ja). Time includes startup and all checks. See workers.tsv for the Wasm thread IDs.

Each request uses a fresh Wasm instance or a separate native CLI with --singleThreaded and RAYON_NUM_THREADS=1. Native peak RSS is the largest per-process peak seen by wait4. It excludes the sum of concurrent children. ARM64 instructions include descendants.

Every twelve rounds balance positions and predecessors.

| Batch | Workers | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---:|---:|---:|---:|---:|---:|
| mixed-fast0 | blood-1 | 197.347 | 195.328 | 213.811 | 50.71 | 1899.92 |
| mixed-fast0 | blood-2 | 124.874 | 120.474 | 127.729 | 64.93 | 1901.13 |
| mixed-fast0 | blood-4 | 122.901 | 117.533 | 130.241 | 65.44 | 1902.10 |
| mixed-fast0 | native-1 | 132.279 | 129.908 | 135.691 | 55.69 | 1068.79 |
| mixed-fast0 | native-2 | 71.368 | 67.829 | 78.414 | 55.62 | 1068.98 |
| mixed-fast0 | native-4 | 73.938 | 69.599 | 83.539 | 47.03 | 1069.11 |
| balanced-fast0 | blood-1 | 83.346 | 81.832 | 84.792 | 33.42 | 836.90 |
| balanced-fast0 | blood-2 | 45.412 | 44.294 | 47.208 | 47.92 | 837.36 |
| balanced-fast0 | blood-4 | 35.890 | 30.951 | 41.447 | 71.55 | 837.59 |
| balanced-fast0 | native-1 | 65.638 | 63.356 | 69.152 | 33.77 | 493.92 |
| balanced-fast0 | native-2 | 34.700 | 32.339 | 42.996 | 27.78 | 494.05 |
| balanced-fast0 | native-4 | 27.701 | 24.261 | 32.222 | 27.80 | 494.14 |
| mixed-fast1 | blood-1 | 193.076 | 191.455 | 195.292 | 46.65 | 1890.85 |
| mixed-fast1 | blood-2 | 120.413 | 115.738 | 128.758 | 56.93 | 1892.06 |
| mixed-fast1 | blood-4 | 119.349 | 114.634 | 130.825 | 57.91 | 1893.01 |
| mixed-fast1 | native-1 | 130.170 | 127.330 | 134.920 | 53.51 | 1052.07 |
| mixed-fast1 | native-2 | 69.036 | 65.574 | 78.303 | 53.42 | 1052.23 |
| mixed-fast1 | native-4 | 73.533 | 66.152 | 89.661 | 50.01 | 1052.37 |
| balanced-fast1 | blood-1 | 80.720 | 79.725 | 87.617 | 29.29 | 862.86 |
| balanced-fast1 | blood-2 | 43.912 | 42.764 | 45.554 | 39.78 | 863.32 |
| balanced-fast1 | blood-4 | 35.689 | 32.793 | 39.314 | 54.52 | 863.55 |
| balanced-fast1 | native-1 | 65.742 | 63.330 | 112.388 | 28.35 | 491.63 |
| balanced-fast1 | native-2 | 34.773 | 32.616 | 43.610 | 29.29 | 491.73 |
| balanced-fast1 | native-4 | 27.864 | 22.029 | 41.609 | 23.45 | 491.89 |

Speedup over the same batch with one Blood worker. Higher is faster.

| Batch | 2 workers | 4 workers | 4 workers, checks/s |
|---|---:|---:|---:|
| mixed-fast0 | 1.580× | 1.606× | 32.55 |
| balanced-fast0 | 1.835× | 2.322× | 111.45 |
| mixed-fast1 | 1.603× | 1.618× | 33.52 |
| balanced-fast1 | 1.838× | 2.262× | 112.08 |

Translated time / native time at the same concurrency. A value above one favors native.

| Batch | 1 worker | 2 workers | 4 workers |
|---|---:|---:|---:|
| mixed-fast0 | 1.492× | 1.750× | 1.662× |
| balanced-fast0 | 1.270× | 1.309× | 1.296× |
| mixed-fast1 | 1.483× | 1.744× | 1.623× |
| balanced-fast1 | 1.228× | 1.263× | 1.281× |
