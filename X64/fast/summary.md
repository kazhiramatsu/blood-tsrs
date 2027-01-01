## tsrs 7.1.0 on x64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 16.893 | 15.030 | 20.041 | 19.62 | n/a |
| jsonc | tsrs-fast | 17.332 | 15.612 | 20.338 | 19.99 | n/a |
| jsonc | node-wasm | 347.592 | 328.349 | 356.754 | 138.77 | n/a |
| jsonc | node-wasm-fast | 346.252 | 325.901 | 359.800 | 138.46 | n/a |
| tsdoc | tsrs | 24.253 | 21.066 | 27.872 | 28.51 | n/a |
| tsdoc | tsrs-fast | 25.428 | 22.907 | 27.209 | 31.55 | n/a |
| tsdoc | node-wasm | 461.264 | 446.276 | 488.394 | 166.15 | n/a |
| tsdoc | node-wasm-fast | 458.067 | 444.747 | 476.863 | 165.60 | n/a |
| date-fns | tsrs | 47.743 | 44.669 | 56.149 | 49.83 | n/a |
| date-fns | tsrs-fast | 51.254 | 47.830 | 62.778 | 52.69 | n/a |
| date-fns | node-wasm | 604.351 | 587.491 | 631.553 | 179.49 | n/a |
| date-fns | node-wasm-fast | 605.846 | 591.468 | 634.914 | 174.75 | n/a |
| locales | tsrs | 83.327 | 77.344 | 91.360 | 64.57 | n/a |
| locales | tsrs-fast | 82.448 | 76.887 | 87.275 | 68.37 | n/a |
| locales | node-wasm | 867.875 | 846.840 | 888.503 | 192.43 | n/a |
| locales | node-wasm-fast | 863.027 | 835.540 | 895.809 | 186.04 | n/a |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.026× | 0.996× | 20.576× | 19.977× |
| tsdoc | 1.048× | 0.993× | 19.019× | 18.014× |
| date-fns | 1.074× | 1.002× | 12.658× | 11.821× |
| locales | 0.989× | 0.994× | 10.415× | 10.467× |
| Geometric mean | 1.034× | 0.997× | 15.071× | 14.526× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 14.457 | 12.351 | 18.530 | 17.43 | n/a |
| jsonc | tsrs-1-fast | 14.099 | 12.460 | 18.742 | 17.57 | n/a |
| jsonc | wasm2blood | 20.004 | 16.270 | 24.972 | 27.70 | n/a |
| jsonc | wasm2blood-fast | 20.890 | 17.583 | 26.115 | 27.64 | n/a |
| tsdoc | tsrs-1 | 24.545 | 23.171 | 33.641 | 28.73 | n/a |
| tsdoc | tsrs-1-fast | 24.958 | 23.934 | 35.056 | 28.77 | n/a |
| tsdoc | wasm2blood | 35.492 | 32.353 | 42.960 | 30.13 | n/a |
| tsdoc | wasm2blood-fast | 37.111 | 34.106 | 42.060 | 29.89 | n/a |
| date-fns | tsrs-1 | 59.467 | 56.898 | 85.261 | 46.02 | n/a |
| date-fns | tsrs-1-fast | 58.426 | 56.062 | 67.884 | 41.74 | n/a |
| date-fns | wasm2blood | 87.517 | 84.498 | 101.900 | 41.06 | n/a |
| date-fns | wasm2blood-fast | 85.639 | 83.031 | 94.898 | 37.11 | n/a |
| locales | tsrs-1 | 121.140 | 116.329 | 134.617 | 58.11 | n/a |
| locales | tsrs-1-fast | 117.039 | 113.905 | 127.099 | 55.95 | n/a |
| locales | wasm2blood | 186.944 | 183.163 | 197.384 | 52.60 | n/a |
| locales | wasm2blood-fast | 181.620 | 177.182 | 186.902 | 48.52 | n/a |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 0.975× | 1.044× | 1.384× | 1.482× |
| tsdoc | 1.017× | 1.046× | 1.446× | 1.487× |
| date-fns | 0.983× | 0.979× | 1.472× | 1.466× |
| locales | 0.966× | 0.972× | 1.543× | 1.552× |
| Geometric mean | 0.985× | 1.009× | 1.460× | 1.496× |

Translated instructions in millions (Cachegrind in separate processes).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 86.61 | 95.17 | 1.099× |
| tsdoc | 198.57 | 206.32 | 1.039× |
| date-fns | 554.71 | 557.83 | 1.006× |
| locales | 1285.74 | 1250.09 | 0.972× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 4.0 | 1.5 | 6.0 | 5.0 |
| jsonc | tsrs-1-fast | 4.0 | 2.0 | 6.0 | 4.0 |
| jsonc | wasm2blood | 5.0 | 2.0 | 7.0 | 6.0 |
| jsonc | wasm2blood-fast | 5.5 | 2.0 | 7.0 | 6.0 |
| tsdoc | tsrs-1 | 8.0 | 2.0 | 10.0 | 12.0 |
| tsdoc | tsrs-1-fast | 8.0 | 2.0 | 9.0 | 11.5 |
| tsdoc | wasm2blood | 11.0 | 3.0 | 14.0 | 17.0 |
| tsdoc | wasm2blood-fast | 10.0 | 3.0 | 13.5 | 17.0 |
| date-fns | tsrs-1 | 24.0 | 7.0 | 31.0 | 25.0 |
| date-fns | tsrs-1-fast | 24.0 | 5.0 | 29.0 | 25.0 |
| date-fns | wasm2blood | 35.0 | 10.0 | 45.0 | 36.0 |
| date-fns | wasm2blood-fast | 35.0 | 7.0 | 42.0 | 37.0 |
| locales | tsrs-1 | 34.0 | 10.0 | 44.0 | 70.0 |
| locales | tsrs-1-fast | 35.0 | 7.0 | 42.0 | 69.0 |
| locales | wasm2blood | 52.0 | 14.0 | 66.0 | 112.0 |
| locales | wasm2blood-fast | 52.0 | 11.0 | 63.0 | 108.0 |
