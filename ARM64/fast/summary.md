## tsrs 7.1.0 on arm64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 13.885 | 12.220 | 16.174 | 19.04 | 47.98 |
| jsonc | tsrs-fast | 14.294 | 12.279 | 17.120 | 19.86 | 54.41 |
| jsonc | node-wasm | 291.707 | 277.254 | 301.506 | 145.73 | 3308.25 |
| jsonc | node-wasm-fast | 296.257 | 279.031 | 311.496 | 146.34 | 3298.14 |
| tsdoc | tsrs | 20.156 | 16.735 | 26.941 | 27.18 | 111.47 |
| tsdoc | tsrs-fast | 20.651 | 16.498 | 25.130 | 29.03 | 117.22 |
| tsdoc | node-wasm | 385.529 | 369.443 | 401.293 | 180.57 | 5174.51 |
| tsdoc | node-wasm-fast | 385.437 | 369.791 | 395.862 | 180.36 | 5088.31 |
| date-fns | tsrs | 37.907 | 32.956 | 44.227 | 46.97 | 296.38 |
| date-fns | tsrs-fast | 38.912 | 35.734 | 46.715 | 48.53 | 352.72 |
| date-fns | node-wasm | 508.833 | 500.608 | 550.072 | 193.67 | 7299.87 |
| date-fns | node-wasm-fast | 513.267 | 489.720 | 528.090 | 186.17 | 7205.63 |
| locales | tsrs | 65.617 | 58.786 | 80.711 | 62.72 | 676.25 |
| locales | tsrs-fast | 59.189 | 52.759 | 76.066 | 65.99 | 724.37 |
| locales | node-wasm | 750.874 | 734.774 | 858.910 | 197.51 | 10059.75 |
| locales | node-wasm-fast | 749.575 | 727.818 | 840.337 | 194.68 | 9944.90 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.029× | 1.016× | 21.009× | 20.726× |
| tsdoc | 1.025× | 1.000× | 19.127× | 18.664× |
| date-fns | 1.027× | 1.009× | 13.423× | 13.190× |
| locales | 0.902× | 0.998× | 11.443× | 12.664× |
| Geometric mean | 0.994× | 1.006× | 15.762× | 15.944× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 11.496 | 10.359 | 11.977 | 16.61 | 43.40 |
| jsonc | tsrs-1-fast | 12.150 | 11.063 | 12.973 | 16.74 | 47.61 |
| jsonc | wasm2blood | 15.717 | 15.339 | 16.340 | 25.54 | 78.44 |
| jsonc | wasm2blood-fast | 16.648 | 15.786 | 17.186 | 25.41 | 86.59 |
| tsdoc | tsrs-1 | 22.103 | 19.606 | 22.909 | 25.83 | 98.63 |
| tsdoc | tsrs-1-fast | 22.497 | 20.709 | 23.284 | 25.88 | 102.40 |
| tsdoc | wasm2blood | 32.041 | 31.543 | 33.059 | 27.90 | 177.60 |
| tsdoc | wasm2blood-fast | 33.046 | 32.592 | 33.544 | 27.90 | 185.08 |
| date-fns | tsrs-1 | 55.325 | 52.695 | 58.769 | 43.39 | 275.77 |
| date-fns | tsrs-1-fast | 55.371 | 53.073 | 56.864 | 38.92 | 273.79 |
| date-fns | wasm2blood | 86.216 | 85.406 | 87.789 | 39.04 | 499.18 |
| date-fns | wasm2blood-fast | 85.325 | 84.145 | 86.637 | 35.11 | 503.81 |
| locales | tsrs-1 | 111.603 | 110.506 | 112.804 | 55.60 | 649.75 |
| locales | tsrs-1-fast | 109.727 | 108.093 | 110.371 | 53.49 | 626.99 |
| locales | wasm2blood | 181.385 | 180.146 | 183.302 | 50.57 | 1152.59 |
| locales | wasm2blood-fast | 177.402 | 176.565 | 178.820 | 46.51 | 1123.07 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.057× | 1.059× | 1.367× | 1.370× |
| tsdoc | 1.018× | 1.031× | 1.450× | 1.469× |
| date-fns | 1.001× | 0.990× | 1.558× | 1.541× |
| locales | 0.983× | 0.978× | 1.625× | 1.617× |
| Geometric mean | 1.014× | 1.014× | 1.497× | 1.496× |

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
| tsdoc | wasm2blood-fast | 8.0 | 2.0 | 10.0 | 17.0 |
| date-fns | tsrs-1 | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | tsrs-1-fast | 22.0 | 4.0 | 26.0 | 24.0 |
| date-fns | wasm2blood | 32.0 | 8.0 | 40.0 | 39.0 |
| date-fns | wasm2blood-fast | 32.0 | 6.0 | 38.0 | 40.0 |
| locales | tsrs-1 | 30.0 | 8.0 | 38.0 | 68.0 |
| locales | tsrs-1-fast | 31.0 | 6.0 | 37.0 | 66.0 |
| locales | wasm2blood | 50.0 | 12.0 | 62.0 | 111.5 |
| locales | wasm2blood-fast | 50.0 | 10.0 | 60.0 | 109.0 |
