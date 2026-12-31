## tsrs 7.1.0 on arm64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 13.530 | 11.666 | 17.644 | 18.88 | 47.93 |
| jsonc | tsrs-fast | 14.734 | 12.683 | 19.213 | 19.94 | 54.40 |
| jsonc | node-wasm | 295.041 | 281.640 | 306.512 | 146.33 | 3312.99 |
| jsonc | node-wasm-fast | 295.061 | 281.301 | 316.085 | 145.94 | 3284.14 |
| tsdoc | tsrs | 20.247 | 16.897 | 26.142 | 28.23 | 111.44 |
| tsdoc | tsrs-fast | 20.874 | 16.995 | 22.730 | 29.19 | 117.08 |
| tsdoc | node-wasm | 383.726 | 368.897 | 399.558 | 180.05 | 5146.62 |
| tsdoc | node-wasm-fast | 392.288 | 377.722 | 404.936 | 180.52 | 5095.55 |
| date-fns | tsrs | 38.637 | 34.538 | 45.782 | 46.90 | 296.44 |
| date-fns | tsrs-fast | 39.863 | 35.224 | 51.294 | 49.99 | 352.58 |
| date-fns | node-wasm | 520.146 | 501.716 | 533.665 | 190.86 | 7300.14 |
| date-fns | node-wasm-fast | 521.416 | 496.638 | 572.225 | 185.69 | 7197.61 |
| locales | tsrs | 63.064 | 55.090 | 74.733 | 62.08 | 676.22 |
| locales | tsrs-fast | 59.250 | 53.479 | 68.767 | 66.03 | 724.28 |
| locales | node-wasm | 757.297 | 745.656 | 776.269 | 198.81 | 10060.89 |
| locales | node-wasm-fast | 761.568 | 736.340 | 787.168 | 196.34 | 9958.06 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.089× | 1.000× | 21.807× | 20.026× |
| tsdoc | 1.031× | 1.022× | 18.952× | 18.793× |
| date-fns | 1.032× | 1.002× | 13.462× | 13.080× |
| locales | 0.940× | 1.006× | 12.008× | 12.854× |
| Geometric mean | 1.021× | 1.008× | 16.077× | 15.860× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 11.012 | 10.535 | 11.756 | 16.61 | 43.40 |
| jsonc | tsrs-1-fast | 11.571 | 10.437 | 12.131 | 16.75 | 47.61 |
| jsonc | wasm2blood | 15.778 | 14.775 | 16.357 | 25.67 | 78.36 |
| jsonc | wasm2blood-fast | 16.855 | 16.216 | 17.296 | 25.53 | 86.57 |
| tsdoc | tsrs-1 | 21.189 | 18.948 | 23.006 | 25.83 | 98.63 |
| tsdoc | tsrs-1-fast | 21.390 | 20.777 | 24.882 | 25.79 | 102.40 |
| tsdoc | wasm2blood | 32.108 | 31.715 | 32.923 | 27.99 | 177.50 |
| tsdoc | wasm2blood-fast | 33.189 | 32.573 | 33.777 | 28.02 | 184.97 |
| date-fns | tsrs-1 | 54.532 | 52.435 | 55.343 | 43.39 | 275.76 |
| date-fns | tsrs-1-fast | 54.306 | 51.639 | 55.487 | 38.92 | 273.79 |
| date-fns | wasm2blood | 86.424 | 85.490 | 87.443 | 39.17 | 498.87 |
| date-fns | wasm2blood-fast | 85.920 | 84.938 | 86.908 | 35.17 | 503.48 |
| locales | tsrs-1 | 110.946 | 108.760 | 114.223 | 55.60 | 649.74 |
| locales | tsrs-1-fast | 108.727 | 106.807 | 110.416 | 53.43 | 626.99 |
| locales | wasm2blood | 182.834 | 180.636 | 184.756 | 50.57 | 1151.97 |
| locales | wasm2blood-fast | 179.423 | 176.787 | 181.519 | 46.51 | 1122.67 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.051× | 1.068× | 1.433× | 1.457× |
| tsdoc | 1.010× | 1.034× | 1.515× | 1.552× |
| date-fns | 0.996× | 0.994× | 1.585× | 1.582× |
| locales | 0.980× | 0.981× | 1.648× | 1.650× |
| Geometric mean | 1.009× | 1.019× | 1.543× | 1.559× |

Translated instructions in millions (hardware counters).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 78.36 | 86.57 | 1.105× |
| tsdoc | 177.50 | 184.97 | 1.042× |
| date-fns | 498.87 | 503.48 | 1.009× |
| locales | 1151.97 | 1122.67 | 0.975× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | tsrs-1-fast | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasm2blood | 4.0 | 1.0 | 5.0 | 6.0 |
| jsonc | wasm2blood-fast | 4.0 | 1.0 | 5.0 | 6.0 |
| tsdoc | tsrs-1 | 6.0 | 1.0 | 7.0 | 10.0 |
| tsdoc | tsrs-1-fast | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | wasm2blood | 8.0 | 2.0 | 10.0 | 17.0 |
| tsdoc | wasm2blood-fast | 8.0 | 2.0 | 10.0 | 17.0 |
| date-fns | tsrs-1 | 20.0 | 5.0 | 25.0 | 24.0 |
| date-fns | tsrs-1-fast | 21.0 | 4.0 | 25.0 | 24.0 |
| date-fns | wasm2blood | 32.0 | 8.0 | 40.0 | 39.0 |
| date-fns | wasm2blood-fast | 32.0 | 6.0 | 38.0 | 40.0 |
| locales | tsrs-1 | 30.0 | 8.0 | 38.0 | 68.0 |
| locales | tsrs-1-fast | 30.0 | 6.0 | 36.0 | 66.0 |
| locales | wasm2blood | 50.0 | 12.0 | 62.0 | 112.0 |
| locales | wasm2blood-fast | 50.0 | 10.0 | 60.0 | 110.0 |
