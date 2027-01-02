## Full check on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.231 | 1.745 | 2.882 | 8.35 | 1.43 |
| startup | blood-tsrs | 4.043 | 3.092 | 4.378 | 17.43 | 4.10 |
| startup | wasmer | 26.027 | 24.966 | 30.159 | 60.28 | 59.88 |
| startup | wasmtime | 3.451 | 2.600 | 4.912 | 25.69 | 9.99 |
| jsonc | native | 11.011 | 9.199 | 13.666 | 17.42 | 47.78 |
| jsonc | blood-tsrs | 15.865 | 12.759 | 18.056 | 27.63 | 86.21 |
| jsonc | wasmer | 38.340 | 36.249 | 48.494 | 60.35 | 161.86 |
| jsonc | wasmtime | 20.539 | 17.180 | 23.864 | 29.70 | 135.54 |
| tsdoc | native | 19.201 | 18.394 | 25.775 | 28.69 | 108.37 |
| tsdoc | blood-tsrs | 27.884 | 26.186 | 38.239 | 30.11 | 197.54 |
| tsdoc | wasmer | 56.366 | 53.953 | 66.319 | 60.50 | 295.54 |
| tsdoc | wasmtime | 36.814 | 35.088 | 47.370 | 35.16 | 298.55 |
| date-fns | native | 46.815 | 45.355 | 55.202 | 46.10 | 298.58 |
| date-fns | blood-tsrs | 67.588 | 66.598 | 75.654 | 41.19 | 549.67 |
| date-fns | wasmer | 104.140 | 101.761 | 116.307 | 78.08 | 749.00 |
| date-fns | wasmtime | 91.249 | 90.199 | 98.618 | 54.70 | 847.58 |
| locales | native | 94.658 | 92.809 | 113.417 | 58.13 | 705.59 |
| locales | blood-tsrs | 145.873 | 144.394 | 151.860 | 52.72 | 1275.82 |
| locales | wasmer | 192.710 | 191.701 | 200.743 | 89.10 | 1601.87 |
| locales | wasmtime | 195.230 | 193.022 | 210.562 | 66.10 | 1885.19 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.155× | 1.172× | 0.289× | 0.678× |
| jsonc | 0.414× | 0.772× | 0.458× | 0.930× |
| tsdoc | 0.495× | 0.757× | 0.498× | 0.856× |
| date-fns | 0.649× | 0.741× | 0.528× | 0.753× |
| locales | 0.757× | 0.747× | 0.592× | 0.798× |
| Geometric mean | 0.563× | 0.754× | 0.516× | 0.832× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 31.112 | 1.000× | 34.02 |
| blood-tsrs | 45.700 | 1.469× | 36.66 |
| wasmer | 81.151 | 2.608× | 71.00 |
| wasmtime | 60.582 | 1.947× | 44.08 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | blood-tsrs | 4.0 | 2.0 | 6.0 | 5.0 |
| jsonc | wasmer | 5.0 | 2.0 | 7.0 | 5.0 |
| jsonc | wasmtime | 5.0 | 2.0 | 7.5 | 6.0 |
| tsdoc | native | 5.0 | 2.0 | 7.0 | 9.0 |
| tsdoc | blood-tsrs | 7.0 | 2.0 | 10.0 | 13.0 |
| tsdoc | wasmer | 8.0 | 3.0 | 11.0 | 17.0 |
| tsdoc | wasmtime | 9.0 | 3.0 | 12.0 | 19.0 |
| date-fns | native | 18.0 | 7.0 | 25.0 | 19.0 |
| date-fns | blood-tsrs | 25.0 | 8.0 | 33.0 | 29.0 |
| date-fns | wasmer | 30.0 | 11.0 | 41.0 | 37.0 |
| date-fns | wasmtime | 34.0 | 12.0 | 46.0 | 40.0 |
| locales | native | 26.0 | 9.0 | 35.0 | 55.0 |
| locales | blood-tsrs | 38.0 | 12.0 | 50.0 | 88.0 |
| locales | wasmer | 44.0 | 15.0 | 60.0 | 105.0 |
| locales | wasmtime | 50.0 | 19.0 | 69.0 | 120.0 |
