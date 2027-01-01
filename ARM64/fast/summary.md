## tsrs 7.1.0 on arm64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 14.114 | 12.546 | 20.591 | 18.91 | 47.99 |
| jsonc | tsrs-fast | 14.449 | 13.153 | 18.188 | 19.30 | 54.43 |
| jsonc | node-wasm | 298.807 | 289.052 | 325.899 | 147.03 | 3311.33 |
| jsonc | node-wasm-fast | 298.524 | 274.533 | 314.337 | 146.85 | 3271.92 |
| tsdoc | tsrs | 20.810 | 19.184 | 33.739 | 28.96 | 111.44 |
| tsdoc | tsrs-fast | 21.599 | 18.110 | 27.583 | 29.25 | 117.12 |
| tsdoc | node-wasm | 392.194 | 378.820 | 414.622 | 180.17 | 5154.64 |
| tsdoc | node-wasm-fast | 393.164 | 365.578 | 426.142 | 179.75 | 5076.79 |
| date-fns | tsrs | 39.646 | 32.324 | 45.281 | 47.45 | 296.59 |
| date-fns | tsrs-fast | 39.208 | 36.368 | 45.647 | 50.18 | 352.61 |
| date-fns | node-wasm | 519.253 | 504.368 | 562.676 | 189.48 | 7296.25 |
| date-fns | node-wasm-fast | 518.385 | 507.499 | 544.528 | 186.40 | 7200.34 |
| locales | tsrs | 63.455 | 57.607 | 73.373 | 62.48 | 676.26 |
| locales | tsrs-fast | 60.066 | 53.332 | 66.446 | 66.06 | 724.17 |
| locales | node-wasm | 768.106 | 745.931 | 788.818 | 196.88 | 10020.77 |
| locales | node-wasm-fast | 760.886 | 744.971 | 791.074 | 195.32 | 9929.58 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.024× | 0.999× | 21.171× | 20.661× |
| tsdoc | 1.038× | 1.002× | 18.847× | 18.203× |
| date-fns | 0.989× | 0.998× | 13.097× | 13.221× |
| locales | 0.947× | 0.991× | 12.105× | 12.667× |
| Geometric mean | 0.999× | 0.998× | 15.859× | 15.842× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 11.176 | 10.092 | 12.348 | 16.61 | 43.40 |
| jsonc | tsrs-1-fast | 11.777 | 10.800 | 12.706 | 16.75 | 47.61 |
| jsonc | wasm2blood | 15.345 | 14.811 | 15.729 | 25.54 | 78.44 |
| jsonc | wasm2blood-fast | 16.497 | 15.744 | 16.995 | 25.37 | 86.59 |
| tsdoc | tsrs-1 | 21.633 | 19.826 | 26.378 | 25.84 | 98.63 |
| tsdoc | tsrs-1-fast | 22.741 | 20.713 | 24.014 | 25.98 | 102.40 |
| tsdoc | wasm2blood | 32.544 | 31.451 | 33.454 | 27.90 | 177.60 |
| tsdoc | wasm2blood-fast | 33.428 | 32.893 | 34.378 | 27.90 | 185.08 |
| date-fns | tsrs-1 | 55.774 | 52.942 | 57.237 | 43.39 | 275.77 |
| date-fns | tsrs-1-fast | 55.593 | 53.156 | 56.738 | 38.92 | 273.79 |
| date-fns | wasm2blood | 88.173 | 87.173 | 89.286 | 39.04 | 499.18 |
| date-fns | wasm2blood-fast | 87.597 | 86.123 | 88.773 | 35.11 | 503.81 |
| locales | tsrs-1 | 114.852 | 112.355 | 119.308 | 55.72 | 649.75 |
| locales | tsrs-1-fast | 112.174 | 109.960 | 114.820 | 53.55 | 626.99 |
| locales | wasm2blood | 187.005 | 185.680 | 188.939 | 50.63 | 1152.59 |
| locales | wasm2blood-fast | 183.712 | 181.963 | 185.661 | 46.51 | 1123.07 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.054× | 1.075× | 1.373× | 1.401× |
| tsdoc | 1.051× | 1.027× | 1.504× | 1.470× |
| date-fns | 0.997× | 0.993× | 1.581× | 1.576× |
| locales | 0.977× | 0.982× | 1.628× | 1.638× |
| Geometric mean | 1.019× | 1.019× | 1.518× | 1.518× |

Translated instructions in millions (hardware counters).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 78.44 | 86.59 | 1.104× |
| tsdoc | 177.60 | 185.08 | 1.042× |
| date-fns | 499.18 | 503.81 | 1.009× |
| locales | 1152.59 | 1123.07 | 0.974× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | tsrs-1-fast | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasm2blood | 4.0 | 1.0 | 5.0 | 6.0 |
| jsonc | wasm2blood-fast | 4.0 | 1.0 | 5.0 | 6.0 |
| tsdoc | tsrs-1 | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | tsrs-1-fast | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | wasm2blood | 8.0 | 2.0 | 10.0 | 17.0 |
| tsdoc | wasm2blood-fast | 8.0 | 2.0 | 10.0 | 18.0 |
| date-fns | tsrs-1 | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | tsrs-1-fast | 22.0 | 4.0 | 26.0 | 24.0 |
| date-fns | wasm2blood | 33.0 | 8.0 | 41.0 | 40.0 |
| date-fns | wasm2blood-fast | 33.0 | 6.0 | 39.0 | 41.0 |
| locales | tsrs-1 | 31.0 | 8.0 | 39.0 | 70.0 |
| locales | tsrs-1-fast | 31.0 | 6.0 | 37.0 | 68.0 |
| locales | wasm2blood | 51.0 | 12.0 | 63.0 | 116.0 |
| locales | wasm2blood-fast | 51.0 | 10.0 | 61.0 | 113.0 |
