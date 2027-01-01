## TSRS_FAST=1 on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.519 | 2.287 | 3.047 | 7.38 | 1.04 |
| startup | blood-tsrs | 3.902 | 3.548 | 6.389 | 15.29 | 3.99 |
| startup | wasmer | 27.280 | 25.716 | 30.617 | 55.18 | 77.65 |
| startup | wasmtime | 3.897 | 3.460 | 4.146 | 22.45 | 8.26 |
| jsonc | native | 12.244 | 11.538 | 12.959 | 16.75 | 47.61 |
| jsonc | blood-tsrs | 16.695 | 16.140 | 17.080 | 25.41 | 86.59 |
| jsonc | wasmer | 41.769 | 40.323 | 45.076 | 55.18 | 179.80 |
| jsonc | wasmtime | 21.328 | 20.569 | 24.965 | 29.32 | 130.15 |
| tsdoc | native | 23.143 | 21.589 | 24.529 | 25.98 | 102.40 |
| tsdoc | blood-tsrs | 33.727 | 32.823 | 36.539 | 27.90 | 185.08 |
| tsdoc | wasmer | 62.175 | 60.581 | 63.341 | 56.23 | 298.37 |
| tsdoc | wasmtime | 44.270 | 43.594 | 45.132 | 32.14 | 272.20 |
| date-fns | native | 54.376 | 52.783 | 56.573 | 38.92 | 273.79 |
| date-fns | blood-tsrs | 87.193 | 85.650 | 88.916 | 35.13 | 503.81 |
| date-fns | wasmer | 124.103 | 122.035 | 128.571 | 69.89 | 695.28 |
| date-fns | wasmtime | 116.355 | 114.739 | 121.211 | 46.22 | 739.46 |
| locales | native | 112.611 | 111.368 | 117.110 | 53.48 | 626.99 |
| locales | blood-tsrs | 184.018 | 182.069 | 199.869 | 46.53 | 1123.07 |
| locales | wasmer | 235.041 | 232.329 | 241.042 | 81.53 | 1421.41 |
| locales | wasmtime | 247.486 | 241.487 | 260.727 | 57.63 | 1596.31 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.143× | 1.001× | 0.277× | 0.681× |
| jsonc | 0.400× | 0.783× | 0.460× | 0.867× |
| tsdoc | 0.542× | 0.762× | 0.496× | 0.868× |
| date-fns | 0.703× | 0.749× | 0.503× | 0.760× |
| locales | 0.783× | 0.744× | 0.571× | 0.807× |
| Geometric mean | 0.588× | 0.759× | 0.506× | 0.824× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 36.294 | 1.000× | 30.85 |
| blood-tsrs | 54.825 | 1.511× | 32.81 |
| wasmer | 93.293 | 2.570× | 64.84 |
| wasmtime | 72.210 | 1.990× | 39.80 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | blood-tsrs | 4.0 | 1.0 | 5.0 | 6.0 |
| jsonc | wasmer | 5.0 | 1.0 | 6.0 | 6.0 |
| jsonc | wasmtime | 6.0 | 2.0 | 8.0 | 7.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | blood-tsrs | 8.0 | 2.0 | 10.0 | 18.0 |
| tsdoc | wasmer | 10.0 | 2.0 | 12.0 | 20.0 |
| tsdoc | wasmtime | 11.0 | 3.0 | 14.0 | 24.0 |
| date-fns | native | 22.0 | 4.0 | 26.0 | 24.0 |
| date-fns | blood-tsrs | 33.0 | 6.0 | 39.0 | 42.0 |
| date-fns | wasmer | 41.0 | 8.0 | 49.0 | 46.5 |
| date-fns | wasmtime | 44.0 | 10.0 | 53.5 | 56.0 |
| locales | native | 31.0 | 6.0 | 37.0 | 68.0 |
| locales | blood-tsrs | 51.0 | 10.0 | 61.0 | 113.0 |
| locales | wasmer | 65.0 | 13.0 | 78.0 | 126.0 |
| locales | wasmtime | 68.5 | 17.0 | 85.5 | 150.0 |
