## tsrs 7.1.0 on x64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 14.428 | 11.506 | 17.896 | 19.82 | n/a |
| jsonc | tsrs-fast | 14.888 | 13.658 | 17.284 | 19.99 | n/a |
| jsonc | node-wasm | 278.914 | 268.673 | 303.506 | 138.93 | n/a |
| jsonc | node-wasm-fast | 280.070 | 268.296 | 305.777 | 135.65 | n/a |
| tsdoc | tsrs | 21.217 | 17.413 | 25.676 | 28.16 | n/a |
| tsdoc | tsrs-fast | 21.121 | 18.083 | 24.339 | 28.54 | n/a |
| tsdoc | node-wasm | 374.766 | 367.090 | 421.692 | 165.79 | n/a |
| tsdoc | node-wasm-fast | 370.221 | 361.365 | 398.677 | 165.39 | n/a |
| date-fns | tsrs | 41.042 | 38.674 | 46.213 | 49.98 | n/a |
| date-fns | tsrs-fast | 43.603 | 38.384 | 49.384 | 51.63 | n/a |
| date-fns | node-wasm | 496.183 | 480.532 | 523.832 | 178.14 | n/a |
| date-fns | node-wasm-fast | 491.034 | 484.169 | 509.235 | 174.37 | n/a |
| locales | tsrs | 71.313 | 61.631 | 79.778 | 64.94 | n/a |
| locales | tsrs-fast | 69.020 | 64.155 | 85.451 | 68.52 | n/a |
| locales | node-wasm | 709.021 | 696.835 | 731.744 | 188.51 | n/a |
| locales | node-wasm-fast | 708.052 | 684.916 | 753.981 | 186.54 | n/a |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.032× | 1.004× | 19.331× | 18.812× |
| tsdoc | 0.995× | 0.988× | 17.664× | 17.529× |
| date-fns | 1.062× | 0.990× | 12.090× | 11.262× |
| locales | 0.968× | 0.999× | 9.942× | 10.259× |
| Geometric mean | 1.014× | 0.995× | 14.233× | 13.971× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 11.607 | 10.389 | 14.587 | 17.42 | n/a |
| jsonc | tsrs-1-fast | 12.723 | 10.922 | 15.656 | 17.58 | n/a |
| jsonc | wasm2blood | 16.997 | 15.394 | 21.801 | 27.74 | n/a |
| jsonc | wasm2blood-fast | 18.474 | 16.195 | 23.050 | 27.64 | n/a |
| tsdoc | tsrs-1 | 21.132 | 20.558 | 27.333 | 28.75 | n/a |
| tsdoc | tsrs-1-fast | 21.853 | 21.307 | 27.176 | 28.76 | n/a |
| tsdoc | wasm2blood | 33.143 | 30.936 | 41.836 | 30.15 | n/a |
| tsdoc | wasm2blood-fast | 34.020 | 31.522 | 41.307 | 30.04 | n/a |
| date-fns | tsrs-1 | 54.749 | 50.328 | 61.734 | 46.02 | n/a |
| date-fns | tsrs-1-fast | 54.626 | 50.007 | 62.149 | 41.73 | n/a |
| date-fns | wasm2blood | 85.669 | 83.138 | 100.347 | 41.18 | n/a |
| date-fns | wasm2blood-fast | 82.023 | 79.941 | 104.692 | 37.13 | n/a |
| locales | tsrs-1 | 107.945 | 103.916 | 117.348 | 58.15 | n/a |
| locales | tsrs-1-fast | 104.483 | 101.943 | 120.298 | 55.91 | n/a |
| locales | wasm2blood | 181.088 | 177.650 | 193.023 | 52.74 | n/a |
| locales | wasm2blood-fast | 175.843 | 171.074 | 183.529 | 48.65 | n/a |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.096× | 1.087× | 1.464× | 1.452× |
| tsdoc | 1.034× | 1.026× | 1.568× | 1.557× |
| date-fns | 0.998× | 0.957× | 1.565× | 1.502× |
| locales | 0.968× | 0.971× | 1.678× | 1.683× |
| Geometric mean | 1.023× | 1.009× | 1.567× | 1.546× |

Translated instructions in millions (Cachegrind in separate processes).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 86.52 | 95.08 | 1.099× |
| tsdoc | 198.31 | 206.05 | 1.039× |
| date-fns | 551.27 | 554.54 | 1.006× |
| locales | 1280.16 | 1244.60 | 0.972× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | tsrs-1-fast | 4.0 | 1.0 | 5.0 | 3.0 |
| jsonc | wasm2blood | 5.0 | 2.0 | 7.0 | 5.0 |
| jsonc | wasm2blood-fast | 4.5 | 1.0 | 5.5 | 5.0 |
| tsdoc | tsrs-1 | 6.0 | 2.0 | 8.0 | 10.0 |
| tsdoc | tsrs-1-fast | 7.0 | 1.0 | 8.0 | 9.0 |
| tsdoc | wasm2blood | 9.0 | 3.0 | 12.0 | 16.0 |
| tsdoc | wasm2blood-fast | 10.0 | 2.0 | 12.0 | 16.0 |
| date-fns | tsrs-1 | 21.0 | 7.0 | 28.0 | 22.0 |
| date-fns | tsrs-1-fast | 22.0 | 4.5 | 26.5 | 22.0 |
| date-fns | wasm2blood | 33.0 | 10.0 | 43.0 | 35.0 |
| date-fns | wasm2blood-fast | 32.0 | 6.0 | 39.0 | 35.0 |
| locales | tsrs-1 | 32.0 | 10.0 | 42.5 | 59.0 |
| locales | tsrs-1-fast | 33.0 | 8.0 | 41.0 | 57.0 |
| locales | wasm2blood | 54.0 | 15.0 | 69.0 | 102.0 |
| locales | wasm2blood-fast | 53.0 | 11.0 | 64.5 | 99.0 |
