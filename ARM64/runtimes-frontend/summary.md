## --noCheck on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.678 | 1.414 | 1.812 | 7.38 | 1.04 |
| startup | blood-tsrs | 2.522 | 2.229 | 3.001 | 15.43 | 3.99 |
| startup | wasmer | 18.484 | 17.865 | 19.075 | 55.18 | 77.65 |
| startup | wasmtime | 2.615 | 2.287 | 2.884 | 22.45 | 8.26 |
| jsonc | native | 5.277 | 4.910 | 8.082 | 15.29 | 24.97 |
| jsonc | blood-tsrs | 6.851 | 6.594 | 7.232 | 22.00 | 45.24 |
| jsonc | wasmer | 23.814 | 22.857 | 28.043 | 55.27 | 133.22 |
| jsonc | wasmtime | 8.869 | 8.473 | 12.873 | 25.40 | 74.48 |
| tsdoc | native | 7.278 | 6.736 | 7.848 | 15.71 | 41.10 |
| tsdoc | blood-tsrs | 10.080 | 9.632 | 10.499 | 25.54 | 73.98 |
| tsdoc | wasmer | 28.010 | 27.453 | 31.326 | 55.32 | 169.06 |
| tsdoc | wasmtime | 13.276 | 12.869 | 13.860 | 28.34 | 117.46 |
| date-fns | native | 21.908 | 20.419 | 23.264 | 36.60 | 159.68 |
| date-fns | blood-tsrs | 31.588 | 31.004 | 32.091 | 35.57 | 285.67 |
| date-fns | wasmer | 51.559 | 50.651 | 52.618 | 65.97 | 451.21 |
| date-fns | wasmtime | 43.427 | 42.751 | 48.319 | 45.93 | 451.15 |
| locales | native | 29.320 | 28.452 | 31.175 | 43.99 | 239.47 |
| locales | blood-tsrs | 46.692 | 46.288 | 47.303 | 41.99 | 430.96 |
| locales | wasmer | 66.205 | 65.499 | 67.624 | 75.81 | 634.43 |
| locales | wasmtime | 63.287 | 62.737 | 63.703 | 53.95 | 667.66 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.136× | 0.965× | 0.280× | 0.687× |
| jsonc | 0.288× | 0.772× | 0.398× | 0.866× |
| tsdoc | 0.360× | 0.759× | 0.462× | 0.901× |
| date-fns | 0.613× | 0.727× | 0.539× | 0.774× |
| locales | 0.705× | 0.738× | 0.554× | 0.778× |
| Geometric mean | 0.460× | 0.749× | 0.484× | 0.828× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 12.533 | 1.000× | 24.93 |
| blood-tsrs | 17.864 | 1.425× | 30.27 |
| wasmer | 38.845 | 3.100× | 62.53 |
| wasmtime | 23.851 | 1.903× | 36.55 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 0.0 |
| jsonc | blood-tsrs | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | wasmer | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | wasmtime | 4.0 | 2.0 | 6.0 | 0.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | blood-tsrs | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | wasmer | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | wasmtime | 7.0 | 3.0 | 10.0 | 0.0 |
| date-fns | native | 15.0 | 4.0 | 19.0 | 0.0 |
| date-fns | blood-tsrs | 21.0 | 5.0 | 26.0 | 0.0 |
| date-fns | wasmer | 24.0 | 8.0 | 32.0 | 0.0 |
| date-fns | wasmtime | 29.0 | 10.0 | 39.0 | 0.0 |
| locales | native | 21.0 | 5.0 | 26.0 | 0.0 |
| locales | blood-tsrs | 33.0 | 8.0 | 41.0 | 0.0 |
| locales | wasmer | 35.0 | 11.0 | 46.0 | 0.0 |
| locales | wasmtime | 43.0 | 15.0 | 58.0 | 0.0 |
