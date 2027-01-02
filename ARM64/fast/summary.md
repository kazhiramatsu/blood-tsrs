## tsrs 7.1.0 on arm64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 9.174 | 7.927 | 12.801 | 18.68 | 47.95 |
| jsonc | tsrs-fast | 10.005 | 8.309 | 15.271 | 18.81 | 54.17 |
| jsonc | node-wasm | 204.283 | 195.197 | 218.022 | 146.88 | 3309.33 |
| jsonc | node-wasm-fast | 206.502 | 196.049 | 218.652 | 146.36 | 3274.40 |
| tsdoc | tsrs | 12.784 | 11.127 | 15.017 | 26.70 | 111.43 |
| tsdoc | tsrs-fast | 13.026 | 11.407 | 16.139 | 27.73 | 117.00 |
| tsdoc | node-wasm | 270.025 | 258.384 | 284.671 | 180.65 | 5116.19 |
| tsdoc | node-wasm-fast | 265.202 | 252.316 | 284.263 | 181.02 | 5033.70 |
| date-fns | tsrs | 25.074 | 21.777 | 30.751 | 45.90 | 296.54 |
| date-fns | tsrs-fast | 24.638 | 22.269 | 27.682 | 48.62 | 352.49 |
| date-fns | node-wasm | 340.613 | 330.064 | 355.978 | 190.77 | 7242.07 |
| date-fns | node-wasm-fast | 343.650 | 329.833 | 352.068 | 186.06 | 7137.70 |
| locales | tsrs | 39.192 | 34.912 | 43.115 | 60.62 | 676.25 |
| locales | tsrs-fast | 36.322 | 32.357 | 44.910 | 64.09 | 724.42 |
| locales | node-wasm | 481.922 | 466.539 | 491.339 | 196.31 | 10039.20 |
| locales | node-wasm-fast | 474.570 | 463.915 | 503.523 | 195.32 | 9919.69 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.091× | 1.011× | 22.268× | 20.640× |
| tsdoc | 1.019× | 0.982× | 21.121× | 20.360× |
| date-fns | 0.983× | 1.009× | 13.584× | 13.948× |
| locales | 0.927× | 0.985× | 12.296× | 13.066× |
| Geometric mean | 1.003× | 0.997× | 16.742× | 16.635× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 7.075 | 6.594 | 7.877 | 16.87 | 43.45 |
| jsonc | tsrs-1-fast | 7.511 | 7.000 | 7.964 | 17.01 | 47.66 |
| jsonc | wasm2blood | 9.868 | 9.619 | 10.389 | 25.64 | 78.41 |
| jsonc | wasm2blood-fast | 10.617 | 10.403 | 10.984 | 25.54 | 86.54 |
| tsdoc | tsrs-1 | 13.506 | 12.702 | 14.406 | 25.95 | 98.69 |
| tsdoc | tsrs-1-fast | 14.004 | 13.415 | 14.760 | 25.98 | 102.47 |
| tsdoc | wasm2blood | 19.867 | 19.464 | 20.152 | 27.57 | 177.46 |
| tsdoc | wasm2blood-fast | 20.636 | 20.220 | 21.059 | 27.51 | 184.92 |
| date-fns | tsrs-1 | 34.299 | 32.841 | 34.896 | 43.64 | 275.88 |
| date-fns | tsrs-1-fast | 34.329 | 33.430 | 34.978 | 39.17 | 273.93 |
| date-fns | wasm2blood | 52.574 | 52.079 | 53.706 | 39.30 | 496.32 |
| date-fns | wasm2blood-fast | 52.252 | 51.925 | 53.007 | 35.24 | 500.77 |
| locales | tsrs-1 | 65.594 | 65.001 | 66.341 | 55.72 | 649.87 |
| locales | tsrs-1-fast | 64.300 | 63.511 | 64.873 | 53.51 | 627.00 |
| locales | wasm2blood | 109.494 | 108.445 | 110.116 | 50.71 | 1148.21 |
| locales | wasm2blood-fast | 107.198 | 105.766 | 107.804 | 46.65 | 1118.59 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.062× | 1.076× | 1.395× | 1.414× |
| tsdoc | 1.037× | 1.039× | 1.471× | 1.474× |
| date-fns | 1.001× | 0.994× | 1.533× | 1.522× |
| locales | 0.980× | 0.979× | 1.669× | 1.667× |
| Geometric mean | 1.019× | 1.021× | 1.514× | 1.516× |

Translated instructions in millions (hardware counters).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 78.41 | 86.54 | 1.104× |
| tsdoc | 177.46 | 184.92 | 1.042× |
| date-fns | 496.32 | 500.77 | 1.009× |
| locales | 1148.21 | 1118.59 | 0.974× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 2.0 | 1.0 | 3.0 | 2.0 |
| jsonc | tsrs-1-fast | 2.0 | 1.0 | 3.0 | 2.0 |
| jsonc | wasm2blood | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasm2blood-fast | 3.0 | 1.0 | 4.0 | 4.0 |
| tsdoc | tsrs-1 | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | tsrs-1-fast | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | wasm2blood | 5.0 | 1.0 | 6.0 | 11.0 |
| tsdoc | wasm2blood-fast | 5.0 | 1.0 | 6.0 | 11.0 |
| date-fns | tsrs-1 | 14.0 | 4.0 | 18.0 | 14.0 |
| date-fns | tsrs-1-fast | 14.0 | 3.0 | 17.0 | 14.0 |
| date-fns | wasm2blood | 21.0 | 5.0 | 26.0 | 23.0 |
| date-fns | wasm2blood-fast | 21.0 | 4.0 | 25.0 | 23.0 |
| locales | tsrs-1 | 20.0 | 5.0 | 25.0 | 37.0 |
| locales | tsrs-1-fast | 21.0 | 4.0 | 25.0 | 36.0 |
| locales | wasm2blood | 32.0 | 8.0 | 40.0 | 64.0 |
| locales | wasm2blood-fast | 32.0 | 6.0 | 38.0 | 62.0 |
