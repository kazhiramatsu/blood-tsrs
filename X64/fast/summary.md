## tsrs 7.1.0 on x64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 16.765 | 13.524 | 22.384 | 19.71 | n/a |
| jsonc | tsrs-fast | 17.780 | 14.905 | 22.052 | 19.82 | n/a |
| jsonc | node-wasm | 345.553 | 338.769 | 357.026 | 138.50 | n/a |
| jsonc | node-wasm-fast | 345.129 | 332.118 | 365.681 | 136.77 | n/a |
| tsdoc | tsrs | 27.224 | 23.479 | 29.498 | 30.91 | n/a |
| tsdoc | tsrs-fast | 25.610 | 22.714 | 30.563 | 28.39 | n/a |
| tsdoc | node-wasm | 465.827 | 455.388 | 487.075 | 167.27 | n/a |
| tsdoc | node-wasm-fast | 464.419 | 449.072 | 496.386 | 166.89 | n/a |
| date-fns | tsrs | 51.074 | 46.892 | 59.810 | 49.96 | n/a |
| date-fns | tsrs-fast | 53.094 | 50.630 | 66.946 | 51.66 | n/a |
| date-fns | node-wasm | 631.897 | 617.899 | 651.682 | 180.57 | n/a |
| date-fns | node-wasm-fast | 631.825 | 606.848 | 663.495 | 175.79 | n/a |
| locales | tsrs | 91.296 | 82.237 | 101.666 | 65.08 | n/a |
| locales | tsrs-fast | 90.292 | 84.258 | 96.307 | 68.23 | n/a |
| locales | node-wasm | 929.849 | 909.094 | 943.892 | 191.03 | n/a |
| locales | node-wasm-fast | 910.455 | 895.642 | 963.945 | 186.74 | n/a |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.061× | 0.999× | 20.611× | 19.411× |
| tsdoc | 0.941× | 0.997× | 17.111× | 18.134× |
| date-fns | 1.040× | 1.000× | 12.372× | 11.900× |
| locales | 0.989× | 0.979× | 10.185× | 10.083× |
| Geometric mean | 1.006× | 0.994× | 14.519× | 14.336× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 15.390 | 13.245 | 21.355 | 17.30 | n/a |
| jsonc | tsrs-1-fast | 16.132 | 13.553 | 19.112 | 17.46 | n/a |
| jsonc | wasm2blood | 21.954 | 19.375 | 27.989 | 27.64 | n/a |
| jsonc | wasm2blood-fast | 23.134 | 20.642 | 29.225 | 27.53 | n/a |
| tsdoc | tsrs-1 | 26.652 | 25.536 | 33.022 | 28.62 | n/a |
| tsdoc | tsrs-1-fast | 27.619 | 26.184 | 36.045 | 28.60 | n/a |
| tsdoc | wasm2blood | 43.357 | 39.785 | 56.045 | 30.19 | n/a |
| tsdoc | wasm2blood-fast | 44.345 | 40.814 | 53.498 | 30.08 | n/a |
| date-fns | tsrs-1 | 68.243 | 64.266 | 80.063 | 46.01 | n/a |
| date-fns | tsrs-1-fast | 68.197 | 64.431 | 82.033 | 41.64 | n/a |
| date-fns | wasm2blood | 110.962 | 109.426 | 119.866 | 41.06 | n/a |
| date-fns | wasm2blood-fast | 108.404 | 107.320 | 115.382 | 37.14 | n/a |
| locales | tsrs-1 | 132.361 | 130.634 | 139.622 | 58.17 | n/a |
| locales | tsrs-1-fast | 130.335 | 127.525 | 146.012 | 55.95 | n/a |
| locales | wasm2blood | 229.656 | 227.721 | 239.354 | 52.61 | n/a |
| locales | wasm2blood-fast | 224.020 | 221.075 | 235.289 | 48.54 | n/a |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.048× | 1.054× | 1.426× | 1.434× |
| tsdoc | 1.036× | 1.023× | 1.627× | 1.606× |
| date-fns | 0.999× | 0.977× | 1.626× | 1.590× |
| locales | 0.985× | 0.975× | 1.735× | 1.719× |
| Geometric mean | 1.017× | 1.007× | 1.600× | 1.584× |

Translated instructions in millions (Cachegrind in separate processes).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 86.59 | 95.19 | 1.099× |
| tsdoc | 198.55 | 206.37 | 1.039× |
| date-fns | 554.94 | 557.88 | 1.005× |
| locales | 1285.39 | 1249.72 | 0.972× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 5.0 | 1.0 | 6.0 | 5.0 |
| jsonc | tsrs-1-fast | 5.0 | 1.0 | 6.0 | 5.0 |
| jsonc | wasm2blood | 6.0 | 2.0 | 8.0 | 7.5 |
| jsonc | wasm2blood-fast | 6.0 | 2.0 | 8.0 | 8.0 |
| tsdoc | tsrs-1 | 8.0 | 2.0 | 10.0 | 12.0 |
| tsdoc | tsrs-1-fast | 9.0 | 1.0 | 10.0 | 12.0 |
| tsdoc | wasm2blood | 11.0 | 3.0 | 14.5 | 21.0 |
| tsdoc | wasm2blood-fast | 13.0 | 2.0 | 15.0 | 21.0 |
| date-fns | tsrs-1 | 27.0 | 8.0 | 34.5 | 29.0 |
| date-fns | tsrs-1-fast | 27.0 | 6.0 | 33.0 | 29.0 |
| date-fns | wasm2blood | 45.0 | 10.0 | 55.0 | 47.0 |
| date-fns | wasm2blood-fast | 45.0 | 7.0 | 52.0 | 47.0 |
| locales | tsrs-1 | 40.0 | 10.0 | 50.5 | 76.0 |
| locales | tsrs-1-fast | 41.0 | 8.0 | 49.0 | 74.0 |
| locales | wasm2blood | 70.0 | 15.0 | 85.0 | 134.0 |
| locales | wasm2blood-fast | 70.0 | 12.0 | 82.0 | 130.0 |
