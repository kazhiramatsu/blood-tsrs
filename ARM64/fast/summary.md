## tsrs 7.1.0 on arm64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 13.103 | 11.991 | 15.931 | 18.78 | 47.96 |
| jsonc | tsrs-fast | 13.878 | 11.483 | 17.595 | 19.11 | 54.49 |
| jsonc | node-wasm | 285.153 | 272.892 | 301.419 | 147.07 | 3309.54 |
| jsonc | node-wasm-fast | 283.248 | 270.485 | 306.902 | 146.21 | 3274.45 |
| tsdoc | tsrs | 19.569 | 16.015 | 23.984 | 27.50 | 111.43 |
| tsdoc | tsrs-fast | 20.206 | 16.234 | 25.792 | 27.51 | 117.57 |
| tsdoc | node-wasm | 367.692 | 356.551 | 388.756 | 180.50 | 5145.19 |
| tsdoc | node-wasm-fast | 373.257 | 358.590 | 401.739 | 180.38 | 5088.84 |
| date-fns | tsrs | 35.333 | 31.238 | 43.128 | 46.97 | 296.60 |
| date-fns | tsrs-fast | 36.542 | 32.700 | 42.196 | 48.82 | 352.63 |
| date-fns | node-wasm | 495.322 | 478.263 | 515.483 | 188.99 | 7294.14 |
| date-fns | node-wasm-fast | 493.599 | 484.007 | 506.579 | 187.10 | 7183.01 |
| locales | tsrs | 61.712 | 54.560 | 70.682 | 62.12 | 676.26 |
| locales | tsrs-fast | 56.734 | 52.288 | 62.139 | 66.10 | 724.19 |
| locales | node-wasm | 732.887 | 715.701 | 768.398 | 198.53 | 10040.39 |
| locales | node-wasm-fast | 728.135 | 714.328 | 762.508 | 195.39 | 9918.32 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.059× | 0.993× | 21.763× | 20.410× |
| tsdoc | 1.033× | 1.015× | 18.789× | 18.472× |
| date-fns | 1.034× | 0.997× | 14.019× | 13.508× |
| locales | 0.919× | 0.994× | 11.876× | 12.834× |
| Geometric mean | 1.010× | 1.000× | 16.153× | 15.989× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 10.395 | 9.630 | 11.244 | 16.61 | 43.39 |
| jsonc | tsrs-1-fast | 11.102 | 9.971 | 11.723 | 16.75 | 47.61 |
| jsonc | wasm2blood | 14.626 | 13.974 | 15.355 | 25.41 | 78.46 |
| jsonc | wasm2blood-fast | 15.519 | 14.699 | 16.207 | 25.28 | 86.59 |
| tsdoc | tsrs-1 | 20.417 | 18.680 | 21.577 | 25.83 | 98.63 |
| tsdoc | tsrs-1-fast | 21.239 | 19.532 | 22.065 | 25.88 | 102.40 |
| tsdoc | wasm2blood | 30.195 | 29.484 | 31.112 | 27.82 | 177.65 |
| tsdoc | wasm2blood-fast | 31.157 | 30.467 | 32.097 | 27.88 | 185.11 |
| date-fns | tsrs-1 | 52.248 | 51.428 | 53.955 | 43.39 | 275.76 |
| date-fns | tsrs-1-fast | 51.932 | 51.157 | 54.220 | 38.92 | 273.79 |
| date-fns | wasm2blood | 82.611 | 81.367 | 85.081 | 39.10 | 499.29 |
| date-fns | wasm2blood-fast | 81.953 | 81.260 | 83.741 | 35.17 | 503.74 |
| locales | tsrs-1 | 107.269 | 106.009 | 109.934 | 55.60 | 649.75 |
| locales | tsrs-1-fast | 105.081 | 103.385 | 129.238 | 53.42 | 626.99 |
| locales | wasm2blood | 176.445 | 174.407 | 179.907 | 50.64 | 1152.74 |
| locales | wasm2blood-fast | 173.374 | 169.778 | 179.950 | 46.58 | 1123.13 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.068× | 1.061× | 1.407× | 1.398× |
| tsdoc | 1.040× | 1.032× | 1.479× | 1.467× |
| date-fns | 0.994× | 0.992× | 1.581× | 1.578× |
| locales | 0.980× | 0.983× | 1.645× | 1.650× |
| Geometric mean | 1.020× | 1.016× | 1.525× | 1.520× |

Translated instructions in millions (hardware counters).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 78.46 | 86.59 | 1.104× |
| tsdoc | 177.65 | 185.11 | 1.042× |
| date-fns | 499.29 | 503.74 | 1.009× |
| locales | 1152.74 | 1123.13 | 0.974× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | tsrs-1-fast | 3.0 | 1.0 | 4.0 | 3.5 |
| jsonc | wasm2blood | 4.0 | 1.0 | 5.0 | 5.0 |
| jsonc | wasm2blood-fast | 4.0 | 1.0 | 5.0 | 5.0 |
| tsdoc | tsrs-1 | 6.0 | 1.0 | 7.0 | 10.0 |
| tsdoc | tsrs-1-fast | 6.0 | 1.0 | 7.0 | 10.0 |
| tsdoc | wasm2blood | 7.0 | 2.0 | 9.0 | 16.0 |
| tsdoc | wasm2blood-fast | 8.0 | 2.0 | 10.0 | 16.0 |
| date-fns | tsrs-1 | 20.0 | 5.0 | 25.0 | 22.5 |
| date-fns | tsrs-1-fast | 21.0 | 4.0 | 25.0 | 23.0 |
| date-fns | wasm2blood | 31.0 | 8.0 | 39.0 | 37.0 |
| date-fns | wasm2blood-fast | 32.0 | 6.0 | 38.0 | 38.0 |
| locales | tsrs-1 | 29.0 | 7.0 | 36.0 | 65.5 |
| locales | tsrs-1-fast | 30.0 | 6.0 | 36.0 | 63.0 |
| locales | wasm2blood | 49.0 | 12.0 | 61.0 | 109.0 |
| locales | wasm2blood-fast | 49.0 | 10.0 | 59.0 | 106.0 |
