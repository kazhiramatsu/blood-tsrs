## tsrs 7.1.0 on x64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 11.896 | 10.170 | 14.307 | 21.08 | n/a |
| jsonc | tsrs-fast | 12.167 | 10.140 | 14.708 | 20.02 | n/a |
| jsonc | node-wasm | 227.118 | 213.784 | 284.978 | 137.69 | n/a |
| jsonc | node-wasm-fast | 225.697 | 218.155 | 242.356 | 138.36 | n/a |
| tsdoc | tsrs | 17.557 | 14.086 | 23.880 | 27.49 | n/a |
| tsdoc | tsrs-fast | 16.687 | 14.792 | 20.358 | 27.46 | n/a |
| tsdoc | node-wasm | 308.260 | 297.917 | 339.298 | 166.01 | n/a |
| tsdoc | node-wasm-fast | 309.928 | 289.062 | 362.588 | 166.16 | n/a |
| date-fns | tsrs | 34.669 | 31.456 | 40.110 | 50.32 | n/a |
| date-fns | tsrs-fast | 35.644 | 32.712 | 41.320 | 53.45 | n/a |
| date-fns | node-wasm | 409.436 | 392.658 | 429.601 | 178.12 | n/a |
| date-fns | node-wasm-fast | 406.665 | 392.635 | 437.843 | 173.72 | n/a |
| locales | tsrs | 54.264 | 47.518 | 79.273 | 65.11 | n/a |
| locales | tsrs-fast | 53.996 | 48.202 | 59.192 | 68.55 | n/a |
| locales | node-wasm | 552.480 | 526.553 | 644.076 | 192.54 | n/a |
| locales | node-wasm-fast | 549.433 | 529.285 | 581.463 | 188.00 | n/a |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 1.023× | 0.994× | 19.092× | 18.550× |
| tsdoc | 0.950× | 1.005× | 17.558× | 18.573× |
| date-fns | 1.028× | 0.993× | 11.810× | 11.409× |
| locales | 0.995× | 0.994× | 10.181× | 10.176× |
| Geometric mean | 0.999× | 0.997× | 14.169× | 14.142× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 10.975 | 8.940 | 12.971 | 17.43 | n/a |
| jsonc | tsrs-1-fast | 11.681 | 9.939 | 13.483 | 17.59 | n/a |
| jsonc | wasm2blood | 15.717 | 13.448 | 17.711 | 27.72 | n/a |
| jsonc | wasm2blood-fast | 15.630 | 13.682 | 19.630 | 27.65 | n/a |
| tsdoc | tsrs-1 | 20.702 | 18.234 | 23.576 | 28.78 | n/a |
| tsdoc | tsrs-1-fast | 20.765 | 18.678 | 24.811 | 28.77 | n/a |
| tsdoc | wasm2blood | 29.299 | 26.534 | 35.625 | 30.11 | n/a |
| tsdoc | wasm2blood-fast | 29.947 | 27.772 | 37.028 | 29.97 | n/a |
| date-fns | tsrs-1 | 44.755 | 42.809 | 58.440 | 45.98 | n/a |
| date-fns | tsrs-1-fast | 44.848 | 41.278 | 74.257 | 41.71 | n/a |
| date-fns | wasm2blood | 68.760 | 65.535 | 74.561 | 41.06 | n/a |
| date-fns | wasm2blood-fast | 65.858 | 61.964 | 78.105 | 37.13 | n/a |
| locales | tsrs-1 | 82.673 | 78.436 | 92.470 | 58.10 | n/a |
| locales | tsrs-1-fast | 79.952 | 76.922 | 94.541 | 55.95 | n/a |
| locales | wasm2blood | 133.161 | 127.236 | 145.857 | 52.55 | n/a |
| locales | wasm2blood-fast | 127.718 | 122.075 | 140.473 | 48.52 | n/a |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.064× | 0.994× | 1.432× | 1.338× |
| tsdoc | 1.003× | 1.022× | 1.415× | 1.442× |
| date-fns | 1.002× | 0.958× | 1.536× | 1.468× |
| locales | 0.967× | 0.959× | 1.611× | 1.597× |
| Geometric mean | 1.009× | 0.983× | 1.496× | 1.459× |

Translated instructions in millions (Cachegrind in separate processes).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 86.61 | 95.17 | 1.099× |
| tsdoc | 198.60 | 206.36 | 1.039× |
| date-fns | 554.86 | 558.01 | 1.006× |
| locales | 1285.94 | 1250.30 | 0.972× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | tsrs-1-fast | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | wasm2blood | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | wasm2blood-fast | 4.0 | 1.0 | 5.0 | 4.0 |
| tsdoc | tsrs-1 | 5.0 | 1.0 | 6.0 | 8.0 |
| tsdoc | tsrs-1-fast | 5.0 | 1.0 | 6.0 | 8.0 |
| tsdoc | wasm2blood | 7.0 | 2.0 | 9.5 | 12.0 |
| tsdoc | wasm2blood-fast | 7.5 | 2.0 | 9.5 | 12.0 |
| date-fns | tsrs-1 | 17.0 | 5.5 | 22.0 | 17.0 |
| date-fns | tsrs-1-fast | 17.0 | 4.0 | 21.0 | 17.0 |
| date-fns | wasm2blood | 28.0 | 8.0 | 36.0 | 24.5 |
| date-fns | wasm2blood-fast | 28.0 | 5.0 | 33.0 | 24.0 |
| locales | tsrs-1 | 25.0 | 8.0 | 33.0 | 43.0 |
| locales | tsrs-1-fast | 26.0 | 6.0 | 32.0 | 42.0 |
| locales | wasm2blood | 43.0 | 12.0 | 55.0 | 70.0 |
| locales | wasm2blood-fast | 43.0 | 8.5 | 52.0 | 68.0 |
