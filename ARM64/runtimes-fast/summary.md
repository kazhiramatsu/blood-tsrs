## TSRS_FAST=1 on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.596 | 2.171 | 6.682 | 7.38 | 1.04 |
| startup | blood-tsrs | 3.879 | 3.594 | 4.135 | 15.09 | 3.99 |
| startup | wasmer | 27.469 | 26.574 | 29.612 | 55.18 | 77.65 |
| startup | wasmtime | 3.982 | 3.379 | 4.215 | 22.45 | 8.26 |
| jsonc | native | 12.236 | 11.448 | 13.080 | 16.74 | 47.61 |
| jsonc | blood-tsrs | 16.826 | 16.321 | 17.210 | 25.41 | 86.59 |
| jsonc | wasmer | 41.964 | 41.056 | 46.398 | 55.19 | 179.80 |
| jsonc | wasmtime | 21.371 | 20.786 | 21.906 | 29.32 | 130.15 |
| tsdoc | native | 22.795 | 21.356 | 24.164 | 25.98 | 102.40 |
| tsdoc | blood-tsrs | 32.798 | 32.395 | 33.819 | 27.90 | 185.08 |
| tsdoc | wasmer | 61.690 | 60.322 | 63.714 | 56.23 | 298.37 |
| tsdoc | wasmtime | 43.458 | 42.350 | 44.785 | 31.62 | 272.20 |
| date-fns | native | 55.429 | 53.150 | 57.407 | 38.92 | 273.79 |
| date-fns | blood-tsrs | 85.853 | 84.752 | 86.623 | 35.11 | 503.81 |
| date-fns | wasmer | 122.757 | 119.598 | 124.478 | 69.88 | 695.28 |
| date-fns | wasmtime | 113.025 | 111.602 | 115.317 | 46.23 | 739.46 |
| locales | native | 109.955 | 107.919 | 111.611 | 53.53 | 626.99 |
| locales | blood-tsrs | 177.861 | 176.636 | 180.128 | 46.51 | 1123.07 |
| locales | wasmer | 227.067 | 220.195 | 231.845 | 81.53 | 1421.41 |
| locales | wasmtime | 235.427 | 233.961 | 238.098 | 57.63 | 1596.31 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.141× | 0.974× | 0.274× | 0.672× |
| jsonc | 0.401× | 0.787× | 0.460× | 0.866× |
| tsdoc | 0.532× | 0.755× | 0.496× | 0.882× |
| date-fns | 0.699× | 0.760× | 0.502× | 0.759× |
| locales | 0.783× | 0.755× | 0.570× | 0.807× |
| Geometric mean | 0.585× | 0.764× | 0.506× | 0.827× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 36.108 | 1.000× | 30.85 |
| blood-tsrs | 53.878 | 1.492× | 32.80 |
| wasmer | 92.166 | 2.553× | 64.84 |
| wasmtime | 70.507 | 1.953× | 39.64 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | blood-tsrs | 4.0 | 1.0 | 5.0 | 6.0 |
| jsonc | wasmer | 5.0 | 1.0 | 6.0 | 6.0 |
| jsonc | wasmtime | 6.0 | 2.0 | 8.0 | 7.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | blood-tsrs | 8.0 | 2.0 | 10.0 | 17.0 |
| tsdoc | wasmer | 10.0 | 2.0 | 12.0 | 20.0 |
| tsdoc | wasmtime | 11.0 | 3.0 | 14.0 | 23.0 |
| date-fns | native | 22.0 | 4.0 | 26.0 | 24.0 |
| date-fns | blood-tsrs | 32.0 | 6.0 | 38.0 | 40.0 |
| date-fns | wasmer | 39.0 | 8.0 | 47.0 | 45.0 |
| date-fns | wasmtime | 41.0 | 9.0 | 50.0 | 54.0 |
| locales | native | 31.0 | 6.0 | 37.0 | 66.0 |
| locales | blood-tsrs | 50.0 | 10.0 | 60.0 | 109.0 |
| locales | wasmer | 62.0 | 13.0 | 75.0 | 123.0 |
| locales | wasmtime | 62.0 | 17.0 | 79.0 | 146.5 |
