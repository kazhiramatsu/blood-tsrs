## tsrs 7.1.0 on arm64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 14.110 | 12.015 | 15.942 | 18.95 | 47.96 |
| jsonc | tsrs-fast | 14.523 | 12.665 | 16.540 | 19.92 | 54.53 |
| jsonc | node-wasm | 295.826 | 282.547 | 324.554 | 146.08 | 3310.71 |
| jsonc | node-wasm-fast | 300.212 | 286.297 | 317.882 | 146.47 | 3276.08 |
| tsdoc | tsrs | 20.425 | 17.947 | 26.027 | 27.83 | 111.44 |
| tsdoc | tsrs-fast | 22.238 | 18.766 | 28.892 | 29.51 | 117.36 |
| tsdoc | node-wasm | 389.121 | 368.585 | 439.431 | 179.82 | 5152.95 |
| tsdoc | node-wasm-fast | 388.315 | 374.365 | 404.274 | 180.35 | 5118.63 |
| date-fns | tsrs | 39.364 | 34.499 | 46.849 | 47.11 | 296.60 |
| date-fns | tsrs-fast | 38.561 | 36.297 | 43.985 | 50.48 | 352.63 |
| date-fns | node-wasm | 516.339 | 500.270 | 561.344 | 191.33 | 7297.44 |
| date-fns | node-wasm-fast | 518.439 | 503.713 | 566.123 | 186.97 | 7218.06 |
| locales | tsrs | 63.933 | 55.067 | 69.832 | 62.41 | 676.19 |
| locales | tsrs-fast | 59.159 | 52.621 | 72.383 | 66.05 | 724.13 |
| locales | node-wasm | 750.573 | 731.416 | 761.513 | 199.65 | 10032.63 |
| locales | node-wasm-fast | 751.927 | 730.563 | 778.685 | 195.72 | 9946.18 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.029× | 1.015× | 20.965× | 20.672× |
| tsdoc | 1.089× | 0.998× | 19.052× | 17.462× |
| date-fns | 0.980× | 1.004× | 13.117× | 13.445× |
| locales | 0.925× | 1.002× | 11.740× | 12.710× |
| Geometric mean | 1.004× | 1.005× | 15.748× | 15.759× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 10.722 | 9.941 | 12.564 | 16.61 | 43.40 |
| jsonc | tsrs-1-fast | 11.628 | 10.448 | 12.613 | 16.75 | 47.61 |
| jsonc | wasm2blood | 15.336 | 14.540 | 15.725 | 25.54 | 78.44 |
| jsonc | wasm2blood-fast | 16.397 | 15.878 | 16.889 | 25.41 | 86.59 |
| tsdoc | tsrs-1 | 20.703 | 19.340 | 23.358 | 25.83 | 98.63 |
| tsdoc | tsrs-1-fast | 21.352 | 20.816 | 23.986 | 25.79 | 102.40 |
| tsdoc | wasm2blood | 31.514 | 30.979 | 32.471 | 27.89 | 177.60 |
| tsdoc | wasm2blood-fast | 32.565 | 32.190 | 33.378 | 27.90 | 185.08 |
| date-fns | tsrs-1 | 54.400 | 53.201 | 55.133 | 43.39 | 275.76 |
| date-fns | tsrs-1-fast | 54.325 | 51.901 | 54.825 | 38.92 | 273.79 |
| date-fns | wasm2blood | 85.537 | 84.688 | 86.839 | 39.04 | 499.18 |
| date-fns | wasm2blood-fast | 84.859 | 83.959 | 85.994 | 35.11 | 503.81 |
| locales | tsrs-1 | 111.262 | 110.506 | 113.385 | 55.59 | 649.75 |
| locales | tsrs-1-fast | 109.114 | 108.123 | 111.420 | 53.48 | 626.99 |
| locales | wasm2blood | 182.070 | 180.421 | 183.855 | 50.57 | 1152.59 |
| locales | wasm2blood-fast | 178.234 | 176.442 | 179.780 | 46.51 | 1123.07 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.084× | 1.069× | 1.430× | 1.410× |
| tsdoc | 1.031× | 1.033× | 1.522× | 1.525× |
| date-fns | 0.999× | 0.992× | 1.572× | 1.562× |
| locales | 0.981× | 0.979× | 1.636× | 1.633× |
| Geometric mean | 1.023× | 1.018× | 1.538× | 1.531× |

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
| jsonc | wasm2blood | 4.0 | 1.0 | 5.0 | 5.0 |
| jsonc | wasm2blood-fast | 4.0 | 1.0 | 5.0 | 6.0 |
| tsdoc | tsrs-1 | 6.0 | 1.0 | 7.0 | 10.0 |
| tsdoc | tsrs-1-fast | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | wasm2blood | 8.0 | 2.0 | 10.0 | 17.0 |
| tsdoc | wasm2blood-fast | 8.0 | 2.0 | 10.0 | 17.0 |
| date-fns | tsrs-1 | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | tsrs-1-fast | 21.0 | 4.0 | 25.0 | 23.0 |
| date-fns | wasm2blood | 32.0 | 8.0 | 40.0 | 39.0 |
| date-fns | wasm2blood-fast | 32.0 | 6.0 | 38.0 | 39.0 |
| locales | tsrs-1 | 30.0 | 8.0 | 38.0 | 68.0 |
| locales | tsrs-1-fast | 31.0 | 6.0 | 37.0 | 66.0 |
| locales | wasm2blood | 50.0 | 12.0 | 62.0 | 112.0 |
| locales | wasm2blood-fast | 50.0 | 10.0 | 60.0 | 109.5 |
