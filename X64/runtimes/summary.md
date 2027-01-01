## Full check on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.022 | 1.554 | 2.495 | 8.45 | 1.43 |
| startup | blood-tsrs | 3.222 | 2.701 | 3.995 | 17.34 | 4.10 |
| startup | wasmer | 22.078 | 20.088 | 25.625 | 60.33 | 59.88 |
| startup | wasmtime | 2.948 | 2.406 | 3.963 | 25.69 | 9.99 |
| jsonc | native | 10.241 | 8.291 | 13.012 | 17.43 | 47.78 |
| jsonc | blood-tsrs | 14.143 | 12.677 | 17.178 | 27.78 | 86.20 |
| jsonc | wasmer | 36.480 | 33.178 | 43.128 | 60.31 | 161.86 |
| jsonc | wasmtime | 17.314 | 15.750 | 22.175 | 29.52 | 135.53 |
| tsdoc | native | 17.255 | 16.191 | 22.909 | 28.72 | 108.37 |
| tsdoc | blood-tsrs | 25.593 | 23.799 | 31.831 | 30.11 | 197.72 |
| tsdoc | wasmer | 51.287 | 49.177 | 58.851 | 60.51 | 295.54 |
| tsdoc | wasmtime | 33.465 | 32.206 | 45.110 | 35.19 | 298.54 |
| date-fns | native | 42.699 | 40.483 | 53.729 | 46.01 | 298.58 |
| date-fns | blood-tsrs | 64.120 | 61.829 | 68.693 | 41.10 | 552.51 |
| date-fns | wasmer | 98.416 | 94.561 | 106.040 | 78.07 | 748.99 |
| date-fns | wasmtime | 87.028 | 84.905 | 108.114 | 54.68 | 847.57 |
| locales | native | 89.592 | 86.795 | 99.979 | 58.10 | 705.59 |
| locales | blood-tsrs | 141.631 | 138.434 | 150.148 | 52.67 | 1280.64 |
| locales | wasmer | 188.037 | 185.170 | 201.371 | 89.04 | 1601.87 |
| locales | wasmtime | 191.201 | 186.841 | 204.388 | 66.05 | 1885.19 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.146× | 1.093× | 0.287× | 0.675× |
| jsonc | 0.388× | 0.817× | 0.461× | 0.941× |
| tsdoc | 0.499× | 0.765× | 0.498× | 0.856× |
| date-fns | 0.652× | 0.737× | 0.526× | 0.752× |
| locales | 0.753× | 0.741× | 0.592× | 0.797× |
| Geometric mean | 0.555× | 0.764× | 0.517× | 0.834× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 28.674 | 1.000× | 34.01 |
| blood-tsrs | 42.580 | 1.485× | 36.68 |
| wasmer | 76.708 | 2.675× | 70.97 |
| wasmtime | 55.723 | 1.943× | 44.01 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | blood-tsrs | 4.0 | 2.0 | 5.0 | 5.0 |
| jsonc | wasmer | 5.0 | 2.0 | 7.0 | 5.0 |
| jsonc | wasmtime | 5.0 | 2.0 | 7.5 | 6.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 9.0 |
| tsdoc | blood-tsrs | 7.5 | 2.0 | 9.5 | 13.0 |
| tsdoc | wasmer | 8.0 | 3.0 | 11.0 | 16.0 |
| tsdoc | wasmtime | 9.0 | 3.0 | 12.0 | 18.0 |
| date-fns | native | 17.0 | 5.5 | 23.0 | 18.0 |
| date-fns | blood-tsrs | 26.0 | 7.0 | 33.5 | 28.0 |
| date-fns | wasmer | 30.0 | 10.0 | 40.5 | 35.0 |
| date-fns | wasmtime | 33.0 | 12.0 | 45.0 | 39.0 |
| locales | native | 25.0 | 8.0 | 33.0 | 52.0 |
| locales | blood-tsrs | 39.0 | 11.0 | 50.0 | 85.0 |
| locales | wasmer | 44.0 | 14.0 | 59.0 | 102.0 |
| locales | wasmtime | 49.0 | 18.0 | 67.0 | 117.0 |
