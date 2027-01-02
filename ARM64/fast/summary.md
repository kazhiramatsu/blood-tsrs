## tsrs 7.1.0 on arm64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 9.754 | 8.441 | 13.443 | 19.28 | 47.90 |
| jsonc | tsrs-fast | 10.241 | 8.279 | 12.276 | 19.07 | 54.15 |
| jsonc | node-wasm | 214.170 | 201.085 | 223.627 | 147.12 | 3312.54 |
| jsonc | node-wasm-fast | 215.360 | 202.839 | 229.336 | 146.93 | 3274.47 |
| tsdoc | tsrs | 13.932 | 11.354 | 15.763 | 27.71 | 111.42 |
| tsdoc | tsrs-fast | 14.027 | 11.328 | 15.912 | 28.82 | 117.17 |
| tsdoc | node-wasm | 277.476 | 265.315 | 290.501 | 180.77 | 5120.90 |
| tsdoc | node-wasm-fast | 275.034 | 261.253 | 288.466 | 180.57 | 5058.16 |
| date-fns | tsrs | 26.362 | 23.038 | 32.447 | 47.10 | 296.60 |
| date-fns | tsrs-fast | 26.531 | 23.194 | 29.405 | 48.81 | 352.74 |
| date-fns | node-wasm | 352.742 | 342.295 | 360.248 | 193.13 | 7251.74 |
| date-fns | node-wasm-fast | 352.785 | 336.330 | 456.661 | 185.56 | 7155.10 |
| locales | tsrs | 40.070 | 35.114 | 46.542 | 61.56 | 676.27 |
| locales | tsrs-fast | 37.606 | 33.802 | 42.536 | 63.66 | 724.34 |
| locales | node-wasm | 490.250 | 480.019 | 499.976 | 203.14 | 10042.30 |
| locales | node-wasm-fast | 486.848 | 475.359 | 511.594 | 192.69 | 9915.01 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.050× | 1.006× | 21.957× | 21.030× |
| tsdoc | 1.007× | 0.991× | 19.916× | 19.607× |
| date-fns | 1.006× | 1.000× | 13.381× | 13.297× |
| locales | 0.939× | 0.993× | 12.235× | 12.946× |
| Geometric mean | 1.000× | 0.997× | 16.357× | 16.323× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 7.766 | 7.276 | 8.053 | 16.61 | 43.40 |
| jsonc | tsrs-1-fast | 8.227 | 7.487 | 8.787 | 16.75 | 47.61 |
| jsonc | wasm2blood | 10.496 | 9.922 | 10.957 | 25.54 | 78.35 |
| jsonc | wasm2blood-fast | 11.294 | 10.722 | 11.706 | 25.48 | 86.50 |
| tsdoc | tsrs-1 | 14.590 | 13.585 | 16.908 | 25.83 | 98.63 |
| tsdoc | tsrs-1-fast | 15.167 | 13.994 | 16.253 | 25.97 | 102.40 |
| tsdoc | wasm2blood | 20.790 | 20.312 | 21.503 | 27.51 | 177.38 |
| tsdoc | wasm2blood-fast | 21.560 | 21.231 | 21.917 | 27.44 | 184.86 |
| date-fns | tsrs-1 | 36.986 | 34.885 | 38.247 | 43.38 | 275.77 |
| date-fns | tsrs-1-fast | 36.920 | 35.315 | 38.021 | 39.10 | 273.79 |
| date-fns | wasm2blood | 55.199 | 54.594 | 55.845 | 39.01 | 495.99 |
| date-fns | wasm2blood-fast | 54.738 | 54.346 | 55.824 | 35.05 | 500.67 |
| locales | tsrs-1 | 69.465 | 68.154 | 71.299 | 55.60 | 649.76 |
| locales | tsrs-1-fast | 67.951 | 67.239 | 70.957 | 53.41 | 626.99 |
| locales | wasm2blood | 112.794 | 112.319 | 113.657 | 50.63 | 1147.78 |
| locales | wasm2blood-fast | 110.220 | 109.094 | 111.238 | 46.58 | 1118.41 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.059× | 1.076× | 1.351× | 1.373× |
| tsdoc | 1.040× | 1.037× | 1.425× | 1.422× |
| date-fns | 0.998× | 0.992× | 1.492× | 1.483× |
| locales | 0.978× | 0.977× | 1.624× | 1.622× |
| Geometric mean | 1.018× | 1.020× | 1.470× | 1.472× |

Translated instructions in millions (hardware counters).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 78.35 | 86.50 | 1.104× |
| tsdoc | 177.38 | 184.86 | 1.042× |
| date-fns | 495.99 | 500.67 | 1.009× |
| locales | 1147.78 | 1118.41 | 0.974× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 2.0 | 1.0 | 3.0 | 3.0 |
| jsonc | tsrs-1-fast | 2.0 | 1.0 | 3.0 | 3.0 |
| jsonc | wasm2blood | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasm2blood-fast | 3.0 | 1.0 | 4.0 | 4.0 |
| tsdoc | tsrs-1 | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | tsrs-1-fast | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | wasm2blood | 5.0 | 1.0 | 6.0 | 11.0 |
| tsdoc | wasm2blood-fast | 5.0 | 1.0 | 6.0 | 11.0 |
| date-fns | tsrs-1 | 15.0 | 4.0 | 19.0 | 15.0 |
| date-fns | tsrs-1-fast | 16.0 | 3.0 | 19.0 | 15.0 |
| date-fns | wasm2blood | 22.0 | 5.0 | 27.0 | 23.0 |
| date-fns | wasm2blood-fast | 22.0 | 4.0 | 26.0 | 23.5 |
| locales | tsrs-1 | 21.5 | 5.0 | 27.0 | 39.0 |
| locales | tsrs-1-fast | 22.0 | 4.0 | 26.0 | 37.0 |
| locales | wasm2blood | 33.0 | 8.0 | 41.0 | 65.0 |
| locales | wasm2blood-fast | 33.0 | 7.0 | 40.0 | 63.0 |
