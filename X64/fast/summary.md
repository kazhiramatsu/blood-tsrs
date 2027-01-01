## tsrs 7.1.0 on x64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 13.986 | 12.124 | 18.904 | 19.62 | 52.69 |
| jsonc | tsrs-fast | 14.602 | 13.451 | 16.845 | 19.89 | 59.29 |
| jsonc | node-wasm | 260.576 | 253.867 | 272.930 | 137.55 | 2702.71 |
| jsonc | node-wasm-fast | 260.532 | 250.705 | 278.494 | 138.38 | 2643.93 |
| tsdoc | tsrs | 21.235 | 18.152 | 24.149 | 31.40 | 122.57 |
| tsdoc | tsrs-fast | 21.344 | 17.790 | 24.260 | 30.86 | 128.61 |
| tsdoc | node-wasm | 356.322 | 348.651 | 372.167 | 165.66 | 4198.52 |
| tsdoc | node-wasm-fast | 351.994 | 336.583 | 363.578 | 166.09 | 4105.68 |
| date-fns | tsrs | 40.237 | 34.827 | 46.837 | 49.60 | 321.19 |
| date-fns | tsrs-fast | 41.198 | 37.467 | 47.306 | 52.71 | 378.67 |
| date-fns | node-wasm | 464.855 | 450.921 | 487.001 | 178.42 | 5981.63 |
| date-fns | node-wasm-fast | 460.888 | 444.258 | 480.164 | 174.08 | 5912.11 |
| locales | tsrs | 64.775 | 56.449 | 73.255 | 64.53 | 734.33 |
| locales | tsrs-fast | 62.429 | 58.284 | 75.105 | 68.44 | 782.54 |
| locales | node-wasm | 657.523 | 644.879 | 678.662 | 191.13 | 8661.28 |
| locales | node-wasm-fast | 657.163 | 644.862 | 672.860 | 187.72 | 8565.77 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.044× | 1.000× | 18.631× | 17.842× |
| tsdoc | 1.005× | 0.988× | 16.780× | 16.492× |
| date-fns | 1.024× | 0.991× | 11.553× | 11.187× |
| locales | 0.964× | 0.999× | 10.151× | 10.527× |
| Geometric mean | 1.009× | 0.995× | 13.837× | 13.644× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 10.046 | 9.128 | 13.183 | 17.44 | 47.78 |
| jsonc | tsrs-1-fast | 10.529 | 9.259 | 13.405 | 17.58 | 52.07 |
| jsonc | wasm2blood | 14.521 | 12.115 | 18.470 | 27.67 | 86.20 |
| jsonc | wasm2blood-fast | 14.404 | 12.860 | 19.777 | 27.59 | 94.84 |
| tsdoc | tsrs-1 | 17.727 | 16.363 | 24.508 | 28.71 | 108.37 |
| tsdoc | tsrs-1-fast | 18.319 | 17.032 | 24.923 | 28.77 | 112.22 |
| tsdoc | wasm2blood | 26.374 | 23.555 | 35.498 | 29.96 | 197.72 |
| tsdoc | wasm2blood-fast | 27.218 | 24.595 | 35.799 | 29.70 | 205.41 |
| date-fns | tsrs-1 | 45.389 | 42.196 | 62.291 | 46.02 | 298.58 |
| date-fns | tsrs-1-fast | 44.307 | 41.845 | 54.795 | 41.71 | 294.33 |
| date-fns | wasm2blood | 67.356 | 64.753 | 73.951 | 41.04 | 552.51 |
| date-fns | wasm2blood-fast | 66.211 | 63.779 | 74.608 | 37.12 | 555.70 |
| locales | tsrs-1 | 91.570 | 87.158 | 112.117 | 58.10 | 705.59 |
| locales | tsrs-1-fast | 88.433 | 84.104 | 106.346 | 55.89 | 679.34 |
| locales | wasm2blood | 142.919 | 140.002 | 148.517 | 52.58 | 1280.64 |
| locales | wasm2blood-fast | 138.650 | 135.665 | 146.305 | 48.52 | 1245.12 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.048× | 0.992× | 1.446× | 1.368× |
| tsdoc | 1.033× | 1.032× | 1.488× | 1.486× |
| date-fns | 0.976× | 0.983× | 1.484× | 1.494× |
| locales | 0.966× | 0.970× | 1.561× | 1.568× |
| Geometric mean | 1.005× | 0.994× | 1.494× | 1.477× |

Translated instructions in millions (Cachegrind in separate processes).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 86.60 | 95.21 | 1.099× |
| tsdoc | 198.60 | 206.38 | 1.039× |
| date-fns | 554.84 | 557.91 | 1.006× |
| locales | 1286.10 | 1250.32 | 0.972× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | tsrs-1-fast | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasm2blood | 4.0 | 1.0 | 5.0 | 5.0 |
| jsonc | wasm2blood-fast | 4.0 | 1.0 | 5.0 | 5.0 |
| tsdoc | tsrs-1 | 5.0 | 1.0 | 6.0 | 9.0 |
| tsdoc | tsrs-1-fast | 5.0 | 1.0 | 6.0 | 9.0 |
| tsdoc | wasm2blood | 7.0 | 2.0 | 10.0 | 13.0 |
| tsdoc | wasm2blood-fast | 7.0 | 2.0 | 9.0 | 13.0 |
| date-fns | tsrs-1 | 17.0 | 6.0 | 23.0 | 19.0 |
| date-fns | tsrs-1-fast | 18.0 | 4.0 | 21.5 | 19.0 |
| date-fns | wasm2blood | 26.0 | 8.0 | 34.0 | 28.0 |
| date-fns | wasm2blood-fast | 26.0 | 5.0 | 31.0 | 28.0 |
| locales | tsrs-1 | 25.0 | 8.5 | 33.5 | 53.0 |
| locales | tsrs-1-fast | 25.0 | 6.0 | 32.0 | 52.0 |
| locales | wasm2blood | 39.0 | 12.0 | 51.0 | 86.0 |
| locales | wasm2blood-fast | 38.0 | 9.0 | 47.0 | 83.0 |
