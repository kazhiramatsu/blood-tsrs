## TSRS_FAST=1 on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 3.059 | 2.609 | 3.651 | 8.35 | n/a |
| startup | blood-tsrs | 4.943 | 4.039 | 5.711 | 17.48 | n/a |
| startup | wasmer | 28.479 | 26.305 | 30.817 | 60.30 | n/a |
| startup | wasmtime | 4.956 | 4.117 | 5.675 | 25.70 | n/a |
| jsonc | native | 12.637 | 11.091 | 14.480 | 18.22 | n/a |
| jsonc | blood-tsrs | 16.942 | 15.202 | 20.764 | 27.65 | n/a |
| jsonc | wasmer | 40.418 | 37.351 | 46.925 | 60.30 | n/a |
| jsonc | wasmtime | 22.011 | 18.345 | 26.158 | 32.84 | n/a |
| tsdoc | native | 21.541 | 19.911 | 27.357 | 28.79 | n/a |
| tsdoc | blood-tsrs | 29.878 | 27.954 | 37.583 | 30.01 | n/a |
| tsdoc | wasmer | 57.584 | 53.629 | 65.765 | 60.51 | n/a |
| tsdoc | wasmtime | 39.123 | 36.561 | 50.749 | 35.82 | n/a |
| date-fns | native | 49.481 | 45.949 | 58.348 | 41.80 | n/a |
| date-fns | blood-tsrs | 71.097 | 69.885 | 81.039 | 37.06 | n/a |
| date-fns | wasmer | 99.401 | 96.578 | 106.076 | 74.37 | n/a |
| date-fns | wasmtime | 88.774 | 86.503 | 98.237 | 50.57 | n/a |
| locales | native | 89.851 | 86.923 | 103.791 | 55.90 | n/a |
| locales | blood-tsrs | 141.869 | 137.715 | 154.046 | 48.54 | n/a |
| locales | wasmer | 176.118 | 170.294 | 220.017 | 86.00 | n/a |
| locales | wasmtime | 180.825 | 172.534 | 240.945 | 62.00 | n/a |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.174× | 0.997× | 0.290× | 0.680× |
| jsonc | 0.419× | 0.770× | 0.459× | 0.842× |
| tsdoc | 0.519× | 0.764× | 0.496× | 0.838× |
| date-fns | 0.715× | 0.801× | 0.498× | 0.733× |
| locales | 0.806× | 0.785× | 0.564× | 0.783× |
| Geometric mean | 0.595× | 0.780× | 0.503× | 0.798× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 33.168 | 1.000× | 33.27 |
| blood-tsrs | 47.535 | 1.433× | 34.96 |
| wasmer | 79.894 | 2.409× | 69.50 |
| wasmtime | 60.975 | 1.838× | 43.82 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | blood-tsrs | 4.0 | 1.0 | 5.0 | 5.0 |
| jsonc | wasmer | 4.0 | 2.0 | 6.0 | 6.0 |
| jsonc | wasmtime | 5.0 | 2.0 | 7.0 | 6.0 |
| tsdoc | native | 5.5 | 1.0 | 7.0 | 9.0 |
| tsdoc | blood-tsrs | 7.0 | 2.0 | 9.0 | 14.0 |
| tsdoc | wasmer | 8.0 | 3.0 | 11.0 | 17.0 |
| tsdoc | wasmtime | 9.0 | 3.0 | 12.0 | 20.0 |
| date-fns | native | 19.0 | 5.0 | 24.0 | 21.0 |
| date-fns | blood-tsrs | 30.0 | 6.0 | 36.0 | 29.0 |
| date-fns | wasmer | 30.0 | 8.0 | 39.0 | 35.0 |
| date-fns | wasmtime | 33.5 | 9.0 | 43.0 | 40.0 |
| locales | native | 28.0 | 8.0 | 36.0 | 49.0 |
| locales | blood-tsrs | 47.0 | 11.0 | 58.5 | 78.0 |
| locales | wasmer | 45.5 | 12.0 | 58.0 | 90.5 |
| locales | wasmtime | 51.0 | 15.0 | 66.5 | 105.0 |
