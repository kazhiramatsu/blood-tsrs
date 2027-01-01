## --noCheck on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.592 | 2.283 | 3.185 | 7.38 | 1.04 |
| startup | blood-tsrs | 3.802 | 3.383 | 4.290 | 15.29 | 3.99 |
| startup | wasmer | 27.040 | 26.271 | 28.140 | 55.18 | 77.65 |
| startup | wasmtime | 3.823 | 3.515 | 4.136 | 22.45 | 8.26 |
| jsonc | native | 7.580 | 6.777 | 8.550 | 15.29 | 24.97 |
| jsonc | blood-tsrs | 9.908 | 9.061 | 12.305 | 24.03 | 45.34 |
| jsonc | wasmer | 34.209 | 33.188 | 35.033 | 55.27 | 133.22 |
| jsonc | wasmtime | 12.471 | 11.752 | 13.998 | 25.40 | 74.48 |
| tsdoc | native | 10.205 | 9.393 | 10.630 | 15.71 | 41.10 |
| tsdoc | blood-tsrs | 14.445 | 13.975 | 14.819 | 25.53 | 74.24 |
| tsdoc | wasmer | 40.310 | 39.497 | 41.216 | 55.32 | 169.06 |
| tsdoc | wasmtime | 18.848 | 18.364 | 19.679 | 26.97 | 117.46 |
| date-fns | native | 31.182 | 28.802 | 32.401 | 36.61 | 159.68 |
| date-fns | blood-tsrs | 46.714 | 46.101 | 47.247 | 35.66 | 288.91 |
| date-fns | wasmer | 78.380 | 77.458 | 79.681 | 68.33 | 451.21 |
| date-fns | wasmtime | 63.390 | 61.235 | 65.519 | 47.50 | 451.15 |
| locales | native | 43.737 | 42.980 | 44.298 | 45.79 | 239.48 |
| locales | blood-tsrs | 70.079 | 68.702 | 71.479 | 42.10 | 435.88 |
| locales | wasmer | 107.671 | 104.489 | 109.117 | 75.81 | 634.43 |
| locales | wasmtime | 97.159 | 91.251 | 99.070 | 53.91 | 667.66 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.141× | 0.994× | 0.277× | 0.681× |
| jsonc | 0.290× | 0.794× | 0.435× | 0.946× |
| tsdoc | 0.358× | 0.766× | 0.462× | 0.947× |
| date-fns | 0.596× | 0.737× | 0.522× | 0.751× |
| locales | 0.651× | 0.721× | 0.555× | 0.781× |
| Geometric mean | 0.448× | 0.754× | 0.491× | 0.851× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 18.022 | 1.000× | 25.19 |
| blood-tsrs | 26.163 | 1.452× | 30.98 |
| wasmer | 58.407 | 3.241× | 63.08 |
| wasmtime | 34.687 | 1.925× | 36.39 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | blood-tsrs | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | wasmer | 5.0 | 2.0 | 7.0 | 0.0 |
| jsonc | wasmtime | 6.0 | 3.0 | 8.0 | 0.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 0.0 |
| tsdoc | blood-tsrs | 8.0 | 2.0 | 10.0 | 0.0 |
| tsdoc | wasmer | 10.0 | 3.0 | 13.0 | 0.0 |
| tsdoc | wasmtime | 11.0 | 4.0 | 15.0 | 0.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 0.0 |
| date-fns | blood-tsrs | 33.0 | 8.0 | 41.0 | 0.0 |
| date-fns | wasmer | 39.0 | 11.0 | 50.0 | 0.0 |
| date-fns | wasmtime | 43.0 | 14.0 | 57.0 | 0.0 |
| locales | native | 31.0 | 8.0 | 38.0 | 0.0 |
| locales | blood-tsrs | 51.0 | 12.0 | 63.0 | 0.0 |
| locales | wasmer | 63.0 | 15.0 | 78.0 | 0.0 |
| locales | wasmtime | 68.0 | 22.0 | 90.0 | 0.0 |
