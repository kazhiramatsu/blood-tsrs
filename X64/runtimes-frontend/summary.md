## --noCheck on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.984 | 2.579 | 3.718 | 8.43 | n/a |
| startup | blood-tsrs | 4.918 | 4.224 | 5.678 | 17.47 | n/a |
| startup | wasmer | 28.846 | 26.335 | 33.394 | 60.29 | n/a |
| startup | wasmtime | 4.654 | 3.632 | 6.078 | 25.70 | n/a |
| jsonc | native | 8.714 | 7.107 | 10.608 | 16.04 | n/a |
| jsonc | blood-tsrs | 12.363 | 10.810 | 13.445 | 26.92 | n/a |
| jsonc | wasmer | 35.115 | 32.965 | 39.224 | 60.30 | n/a |
| jsonc | wasmtime | 14.444 | 12.278 | 17.586 | 28.92 | n/a |
| tsdoc | native | 11.791 | 8.972 | 13.526 | 16.52 | n/a |
| tsdoc | blood-tsrs | 16.296 | 14.100 | 22.881 | 28.23 | n/a |
| tsdoc | wasmer | 40.166 | 38.447 | 52.249 | 60.30 | n/a |
| tsdoc | wasmtime | 19.147 | 17.722 | 25.795 | 33.88 | n/a |
| date-fns | native | 31.357 | 29.044 | 33.592 | 39.14 | n/a |
| date-fns | blood-tsrs | 47.539 | 45.656 | 54.380 | 37.91 | n/a |
| date-fns | wasmer | 72.213 | 68.329 | 122.301 | 75.32 | n/a |
| date-fns | wasmtime | 56.000 | 54.521 | 74.632 | 51.94 | n/a |
| locales | native | 42.362 | 39.432 | 50.876 | 48.16 | n/a |
| locales | blood-tsrs | 68.425 | 65.887 | 73.465 | 44.40 | n/a |
| locales | wasmer | 88.678 | 83.782 | 124.565 | 80.29 | n/a |
| locales | wasmtime | 80.168 | 76.499 | 90.940 | 58.33 | n/a |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.171× | 1.057× | 0.290× | 0.680× |
| jsonc | 0.352× | 0.856× | 0.447× | 0.931× |
| tsdoc | 0.406× | 0.851× | 0.468× | 0.833× |
| date-fns | 0.658× | 0.849× | 0.503× | 0.730× |
| locales | 0.772× | 0.854× | 0.553× | 0.761× |
| Geometric mean | 0.519× | 0.852× | 0.491× | 0.810× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 19.221 | 1.000× | 26.58 |
| blood-tsrs | 28.452 | 1.480× | 33.63 |
| wasmer | 54.821 | 2.852× | 68.48 |
| wasmtime | 33.381 | 1.737× | 41.51 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | blood-tsrs | 4.0 | 2.0 | 6.0 | 0.0 |
| jsonc | wasmer | 5.0 | 2.0 | 7.0 | 0.0 |
| jsonc | wasmtime | 5.5 | 3.0 | 8.0 | 0.0 |
| tsdoc | native | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | blood-tsrs | 8.0 | 3.0 | 11.0 | 0.0 |
| tsdoc | wasmer | 9.0 | 4.0 | 12.5 | 0.0 |
| tsdoc | wasmtime | 9.0 | 4.0 | 14.0 | 0.0 |
| date-fns | native | 19.0 | 7.0 | 26.0 | 0.0 |
| date-fns | blood-tsrs | 31.0 | 10.0 | 41.0 | 0.0 |
| date-fns | wasmer | 30.0 | 13.0 | 44.0 | 0.0 |
| date-fns | wasmtime | 35.0 | 15.0 | 49.5 | 0.0 |
| locales | native | 27.0 | 10.0 | 37.5 | 1.0 |
| locales | blood-tsrs | 47.0 | 14.0 | 61.0 | 0.0 |
| locales | wasmer | 46.0 | 15.0 | 61.0 | 0.0 |
| locales | wasmtime | 53.0 | 20.0 | 74.0 | 0.0 |
