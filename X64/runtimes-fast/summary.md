## TSRS_FAST=1 on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.318 | 1.824 | 3.025 | 8.43 | 1.43 |
| startup | blood-tsrs | 4.126 | 3.542 | 5.043 | 17.49 | 4.10 |
| startup | wasmer | 26.619 | 25.556 | 29.707 | 60.36 | 59.88 |
| startup | wasmtime | 3.961 | 2.680 | 4.550 | 25.69 | 9.99 |
| jsonc | native | 11.446 | 10.072 | 14.635 | 17.58 | 52.07 |
| jsonc | blood-tsrs | 16.407 | 14.571 | 21.198 | 27.63 | 94.88 |
| jsonc | wasmer | 39.990 | 38.861 | 48.121 | 60.36 | 171.63 |
| jsonc | wasmtime | 19.483 | 18.123 | 24.617 | 31.21 | 147.19 |
| tsdoc | native | 19.818 | 19.064 | 27.352 | 28.71 | 112.22 |
| tsdoc | blood-tsrs | 28.854 | 26.907 | 37.470 | 30.00 | 205.26 |
| tsdoc | wasmer | 56.187 | 54.649 | 70.276 | 60.50 | 304.12 |
| tsdoc | wasmtime | 37.600 | 36.041 | 50.156 | 35.18 | 308.71 |
| date-fns | native | 46.521 | 44.884 | 54.265 | 41.71 | 294.32 |
| date-fns | blood-tsrs | 67.157 | 65.869 | 70.694 | 37.13 | 552.92 |
| date-fns | wasmer | 102.981 | 102.130 | 120.514 | 74.37 | 736.08 |
| date-fns | wasmtime | 89.593 | 88.158 | 102.391 | 50.58 | 829.14 |
| locales | native | 92.084 | 89.892 | 102.813 | 55.90 | 679.35 |
| locales | blood-tsrs | 142.128 | 140.622 | 151.685 | 48.66 | 1240.40 |
| locales | wasmer | 189.083 | 187.506 | 210.280 | 86.00 | 1541.19 |
| locales | wasmtime | 188.583 | 186.266 | 197.146 | 61.95 | 1807.55 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.155× | 1.042× | 0.290× | 0.681× |
| jsonc | 0.410× | 0.842× | 0.458× | 0.885× |
| tsdoc | 0.514× | 0.767× | 0.496× | 0.853× |
| date-fns | 0.652× | 0.750× | 0.499× | 0.734× |
| locales | 0.752× | 0.754× | 0.566× | 0.785× |
| Geometric mean | 0.567× | 0.777× | 0.503× | 0.812× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 31.397 | 1.000× | 32.93 |
| blood-tsrs | 46.105 | 1.468× | 34.98 |
| wasmer | 81.330 | 2.590× | 69.52 |
| wasmtime | 59.314 | 1.889× | 43.07 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | blood-tsrs | 4.0 | 1.0 | 5.5 | 5.0 |
| jsonc | wasmer | 5.0 | 1.0 | 6.0 | 5.0 |
| jsonc | wasmtime | 6.0 | 2.0 | 7.5 | 6.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 9.0 |
| tsdoc | blood-tsrs | 7.0 | 2.0 | 9.0 | 14.0 |
| tsdoc | wasmer | 8.0 | 2.0 | 10.0 | 17.0 |
| tsdoc | wasmtime | 9.0 | 3.0 | 12.0 | 19.0 |
| date-fns | native | 18.0 | 4.0 | 22.0 | 19.0 |
| date-fns | blood-tsrs | 25.0 | 5.0 | 31.0 | 29.0 |
| date-fns | wasmer | 30.0 | 7.0 | 37.0 | 37.0 |
| date-fns | wasmtime | 34.0 | 8.0 | 42.0 | 40.0 |
| locales | native | 26.0 | 6.0 | 32.0 | 53.0 |
| locales | blood-tsrs | 39.0 | 9.0 | 48.0 | 85.0 |
| locales | wasmer | 45.0 | 12.0 | 57.0 | 100.0 |
| locales | wasmtime | 50.0 | 15.0 | 65.0 | 115.0 |
