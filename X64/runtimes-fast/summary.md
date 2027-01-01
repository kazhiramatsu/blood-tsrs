## TSRS_FAST=1 on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.947 | 1.567 | 5.051 | 8.35 | 1.43 |
| startup | blood-tsrs | 3.335 | 2.541 | 3.863 | 17.39 | 4.10 |
| startup | wasmer | 21.084 | 19.692 | 25.819 | 60.30 | 59.88 |
| startup | wasmtime | 3.143 | 2.434 | 5.010 | 25.70 | 9.99 |
| jsonc | native | 10.314 | 8.689 | 13.516 | 17.57 | 52.07 |
| jsonc | blood-tsrs | 14.332 | 12.867 | 17.664 | 27.68 | 94.84 |
| jsonc | wasmer | 35.659 | 34.180 | 43.228 | 60.37 | 171.63 |
| jsonc | wasmtime | 17.783 | 16.464 | 21.918 | 32.07 | 147.19 |
| tsdoc | native | 17.912 | 16.856 | 24.820 | 28.77 | 112.22 |
| tsdoc | blood-tsrs | 25.832 | 24.619 | 35.265 | 30.03 | 205.41 |
| tsdoc | wasmer | 51.127 | 48.215 | 61.142 | 60.51 | 304.12 |
| tsdoc | wasmtime | 34.134 | 33.520 | 46.625 | 35.19 | 308.71 |
| date-fns | native | 41.815 | 39.600 | 49.020 | 41.71 | 294.32 |
| date-fns | blood-tsrs | 62.915 | 60.781 | 71.476 | 37.14 | 555.70 |
| date-fns | wasmer | 97.154 | 93.900 | 108.941 | 74.37 | 736.08 |
| date-fns | wasmtime | 83.957 | 82.305 | 101.049 | 50.57 | 829.14 |
| locales | native | 83.948 | 79.859 | 105.741 | 55.88 | 679.34 |
| locales | blood-tsrs | 134.104 | 129.555 | 146.230 | 48.53 | 1245.12 |
| locales | wasmer | 178.384 | 175.819 | 188.203 | 86.00 | 1541.19 |
| locales | wasmtime | 180.372 | 173.948 | 201.872 | 61.94 | 1807.54 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.158× | 1.061× | 0.288× | 0.677× |
| jsonc | 0.402× | 0.806× | 0.459× | 0.863× |
| tsdoc | 0.505× | 0.757× | 0.496× | 0.853× |
| date-fns | 0.648× | 0.749× | 0.499× | 0.734× |
| locales | 0.752× | 0.743× | 0.564× | 0.784× |
| Geometric mean | 0.561× | 0.764× | 0.503× | 0.807× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 28.378 | 1.000× | 32.95 |
| blood-tsrs | 42.040 | 1.481× | 34.99 |
| wasmer | 74.974 | 2.642× | 69.52 |
| wasmtime | 55.062 | 1.940× | 43.36 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | blood-tsrs | 4.0 | 1.0 | 5.0 | 5.0 |
| jsonc | wasmer | 4.5 | 1.0 | 5.5 | 5.0 |
| jsonc | wasmtime | 5.0 | 2.0 | 7.0 | 6.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 8.0 |
| tsdoc | blood-tsrs | 7.0 | 2.0 | 9.0 | 13.0 |
| tsdoc | wasmer | 8.0 | 2.0 | 10.0 | 16.0 |
| tsdoc | wasmtime | 10.0 | 2.0 | 12.0 | 18.0 |
| date-fns | native | 17.0 | 3.0 | 20.0 | 18.0 |
| date-fns | blood-tsrs | 25.0 | 5.0 | 30.0 | 28.0 |
| date-fns | wasmer | 29.5 | 7.0 | 36.5 | 35.0 |
| date-fns | wasmtime | 32.0 | 7.0 | 40.0 | 38.0 |
| locales | native | 24.0 | 5.0 | 29.0 | 49.0 |
| locales | blood-tsrs | 38.0 | 8.0 | 46.0 | 81.0 |
| locales | wasmer | 44.0 | 11.0 | 56.0 | 97.0 |
| locales | wasmtime | 48.0 | 13.0 | 61.0 | 110.0 |
