## tsrs 7.1.0 on x64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 14.049 | 12.608 | 16.243 | 19.69 | 52.72 |
| jsonc | tsrs-fast | 14.986 | 11.376 | 18.439 | 19.92 | 59.39 |
| jsonc | node-wasm | 253.961 | 247.232 | 262.929 | 137.66 | 2705.80 |
| jsonc | node-wasm-fast | 253.704 | 245.419 | 267.284 | 138.36 | 2648.55 |
| tsdoc | tsrs | 20.633 | 17.453 | 23.622 | 30.72 | 122.55 |
| tsdoc | tsrs-fast | 20.262 | 16.095 | 24.292 | 29.24 | 128.54 |
| tsdoc | node-wasm | 344.353 | 333.309 | 356.401 | 166.57 | 4195.23 |
| tsdoc | node-wasm-fast | 339.219 | 328.403 | 358.473 | 165.44 | 4074.52 |
| date-fns | tsrs | 38.621 | 34.056 | 47.060 | 49.83 | 321.28 |
| date-fns | tsrs-fast | 40.507 | 36.978 | 46.830 | 51.74 | 378.78 |
| date-fns | node-wasm | 453.582 | 440.335 | 473.958 | 180.23 | 6007.51 |
| date-fns | node-wasm-fast | 452.890 | 442.920 | 477.570 | 175.98 | 5913.05 |
| locales | tsrs | 64.358 | 58.373 | 72.234 | 65.07 | 734.27 |
| locales | tsrs-fast | 61.847 | 58.301 | 66.779 | 68.42 | 782.69 |
| locales | node-wasm | 650.981 | 641.948 | 682.735 | 193.18 | 8652.24 |
| locales | node-wasm-fast | 644.661 | 623.066 | 666.086 | 186.99 | 8531.75 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.067× | 0.999× | 18.077× | 16.929× |
| tsdoc | 0.982× | 0.985× | 16.690× | 16.742× |
| date-fns | 1.049× | 0.998× | 11.744× | 11.180× |
| locales | 0.961× | 0.990× | 10.115× | 10.423× |
| Geometric mean | 1.014× | 0.993× | 13.759× | 13.481× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 9.335 | 8.447 | 12.089 | 17.44 | 47.78 |
| jsonc | tsrs-1-fast | 9.497 | 8.561 | 12.846 | 17.58 | 52.07 |
| jsonc | wasm2blood | 13.884 | 11.753 | 17.177 | 27.72 | 86.21 |
| jsonc | wasm2blood-fast | 13.518 | 12.420 | 17.112 | 27.67 | 94.88 |
| tsdoc | tsrs-1 | 17.745 | 16.733 | 23.695 | 28.68 | 108.37 |
| tsdoc | tsrs-1-fast | 18.141 | 17.201 | 23.113 | 28.77 | 112.22 |
| tsdoc | wasm2blood | 25.995 | 23.815 | 36.299 | 29.82 | 197.54 |
| tsdoc | wasm2blood-fast | 27.081 | 24.715 | 34.605 | 29.73 | 205.26 |
| date-fns | tsrs-1 | 43.100 | 40.058 | 49.536 | 46.00 | 298.58 |
| date-fns | tsrs-1-fast | 41.795 | 40.555 | 48.911 | 41.71 | 294.32 |
| date-fns | wasm2blood | 64.144 | 62.186 | 72.895 | 41.23 | 549.67 |
| date-fns | wasm2blood-fast | 63.104 | 60.779 | 72.218 | 37.14 | 552.92 |
| locales | tsrs-1 | 91.488 | 89.319 | 104.283 | 58.11 | 705.59 |
| locales | tsrs-1-fast | 88.779 | 87.009 | 113.242 | 55.89 | 679.35 |
| locales | wasm2blood | 143.620 | 141.177 | 146.946 | 52.72 | 1275.82 |
| locales | wasm2blood-fast | 139.986 | 137.257 | 147.279 | 48.68 | 1240.40 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.017× | 0.974× | 1.487× | 1.423× |
| tsdoc | 1.022× | 1.042× | 1.465× | 1.493× |
| date-fns | 0.970× | 0.984× | 1.488× | 1.510× |
| locales | 0.970× | 0.975× | 1.570× | 1.577× |
| Geometric mean | 0.995× | 0.993× | 1.502× | 1.500× |

Translated instructions in millions (Cachegrind in separate processes).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 86.60 | 95.23 | 1.100× |
| tsdoc | 198.42 | 206.23 | 1.039× |
| date-fns | 551.90 | 555.02 | 1.006× |
| locales | 1281.12 | 1245.45 | 0.972× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | tsrs-1-fast | 3.0 | 1.0 | 4.0 | 3.5 |
| jsonc | wasm2blood | 4.0 | 2.0 | 5.0 | 5.0 |
| jsonc | wasm2blood-fast | 4.0 | 1.0 | 5.0 | 4.5 |
| tsdoc | tsrs-1 | 5.0 | 1.5 | 6.0 | 8.5 |
| tsdoc | tsrs-1-fast | 5.0 | 1.0 | 6.0 | 8.5 |
| tsdoc | wasm2blood | 7.0 | 2.0 | 9.0 | 13.0 |
| tsdoc | wasm2blood-fast | 7.0 | 2.0 | 9.0 | 12.0 |
| date-fns | tsrs-1 | 17.0 | 5.0 | 22.0 | 18.0 |
| date-fns | tsrs-1-fast | 17.0 | 4.0 | 21.0 | 18.0 |
| date-fns | wasm2blood | 24.0 | 7.0 | 31.0 | 28.0 |
| date-fns | wasm2blood-fast | 25.0 | 5.0 | 30.0 | 28.0 |
| locales | tsrs-1 | 25.0 | 8.0 | 33.5 | 53.0 |
| locales | tsrs-1-fast | 26.0 | 6.0 | 32.0 | 52.0 |
| locales | wasm2blood | 38.0 | 11.0 | 49.0 | 86.0 |
| locales | wasm2blood-fast | 38.0 | 9.0 | 47.0 | 84.0 |
