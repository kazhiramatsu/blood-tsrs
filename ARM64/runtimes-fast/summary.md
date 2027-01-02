## TSRS_FAST=1 on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.640 | 1.453 | 2.419 | 7.38 | 1.04 |
| startup | blood-tsrs | 2.562 | 2.278 | 2.786 | 15.43 | 3.99 |
| startup | wasmer | 18.715 | 18.359 | 21.879 | 55.18 | 77.65 |
| startup | wasmtime | 2.671 | 2.371 | 2.863 | 22.45 | 8.26 |
| jsonc | native | 8.403 | 7.842 | 9.063 | 16.74 | 47.61 |
| jsonc | blood-tsrs | 11.630 | 11.141 | 11.853 | 25.48 | 86.50 |
| jsonc | wasmer | 29.562 | 28.990 | 33.130 | 55.18 | 179.80 |
| jsonc | wasmtime | 15.130 | 14.770 | 15.403 | 26.25 | 130.15 |
| tsdoc | native | 15.180 | 14.090 | 15.844 | 19.51 | 102.40 |
| tsdoc | blood-tsrs | 21.939 | 21.137 | 22.217 | 27.44 | 184.86 |
| tsdoc | wasmer | 42.033 | 41.090 | 43.945 | 56.23 | 298.37 |
| tsdoc | wasmtime | 29.676 | 28.939 | 30.030 | 31.49 | 272.20 |
| date-fns | native | 36.966 | 36.345 | 37.827 | 38.92 | 273.79 |
| date-fns | blood-tsrs | 54.523 | 53.896 | 55.431 | 35.05 | 500.67 |
| date-fns | wasmer | 79.284 | 78.359 | 81.585 | 69.90 | 695.28 |
| date-fns | wasmtime | 75.265 | 74.529 | 75.806 | 46.22 | 739.46 |
| locales | native | 67.588 | 66.478 | 69.218 | 53.42 | 626.99 |
| locales | blood-tsrs | 109.880 | 107.952 | 111.617 | 46.58 | 1118.41 |
| locales | wasmer | 144.541 | 143.584 | 145.729 | 81.53 | 1421.41 |
| locales | wasmtime | 154.481 | 153.530 | 156.340 | 57.63 | 1596.31 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.137× | 0.959× | 0.280× | 0.687× |
| jsonc | 0.393× | 0.769× | 0.462× | 0.971× |
| tsdoc | 0.522× | 0.739× | 0.488× | 0.871× |
| date-fns | 0.688× | 0.724× | 0.501× | 0.758× |
| locales | 0.760× | 0.711× | 0.571× | 0.808× |
| Geometric mean | 0.572× | 0.736× | 0.504× | 0.848× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 23.760 | 1.000× | 28.71 |
| blood-tsrs | 35.162 | 1.480× | 32.69 |
| wasmer | 61.429 | 2.585× | 64.85 |
| wasmtime | 47.800 | 2.012× | 38.52 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 3.0 |
| jsonc | blood-tsrs | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasmer | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasmtime | 4.0 | 1.0 | 5.0 | 5.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | blood-tsrs | 5.0 | 1.0 | 6.0 | 11.0 |
| tsdoc | wasmer | 6.0 | 2.0 | 8.0 | 13.0 |
| tsdoc | wasmtime | 7.0 | 2.0 | 9.0 | 15.0 |
| date-fns | native | 15.0 | 3.0 | 18.0 | 15.0 |
| date-fns | blood-tsrs | 22.0 | 4.0 | 26.0 | 23.0 |
| date-fns | wasmer | 24.0 | 5.0 | 29.0 | 28.5 |
| date-fns | wasmtime | 29.0 | 7.0 | 36.0 | 33.0 |
| locales | native | 22.0 | 4.0 | 26.0 | 37.0 |
| locales | blood-tsrs | 33.0 | 7.0 | 40.0 | 63.0 |
| locales | wasmer | 36.0 | 9.0 | 45.0 | 79.0 |
| locales | wasmtime | 43.0 | 12.0 | 55.0 | 93.0 |
