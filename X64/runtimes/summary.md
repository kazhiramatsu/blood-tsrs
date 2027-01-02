## Full check on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.800 | 2.353 | 3.292 | 8.38 | n/a |
| startup | blood-tsrs | 4.922 | 3.688 | 5.439 | 17.61 | n/a |
| startup | wasmer | 29.099 | 26.905 | 33.459 | 60.30 | n/a |
| startup | wasmtime | 4.370 | 3.144 | 5.067 | 25.70 | n/a |
| jsonc | native | 12.786 | 10.833 | 14.481 | 17.43 | n/a |
| jsonc | blood-tsrs | 17.533 | 16.097 | 20.943 | 27.73 | n/a |
| jsonc | wasmer | 42.789 | 40.601 | 49.993 | 60.29 | n/a |
| jsonc | wasmtime | 22.932 | 20.081 | 27.774 | 32.83 | n/a |
| tsdoc | native | 21.755 | 20.311 | 27.441 | 28.75 | n/a |
| tsdoc | blood-tsrs | 32.935 | 30.801 | 40.112 | 30.16 | n/a |
| tsdoc | wasmer | 63.559 | 61.193 | 69.819 | 60.51 | n/a |
| tsdoc | wasmtime | 45.826 | 43.363 | 58.651 | 36.30 | n/a |
| date-fns | native | 53.945 | 51.062 | 62.429 | 45.97 | n/a |
| date-fns | blood-tsrs | 85.365 | 83.781 | 93.902 | 41.21 | n/a |
| date-fns | wasmer | 122.773 | 120.462 | 136.197 | 78.11 | n/a |
| date-fns | wasmtime | 118.926 | 115.654 | 128.197 | 54.69 | n/a |
| locales | native | 106.775 | 103.649 | 128.753 | 58.09 | n/a |
| locales | blood-tsrs | 179.992 | 176.127 | 188.095 | 52.74 | n/a |
| locales | wasmer | 222.387 | 219.717 | 235.472 | 89.10 | n/a |
| locales | wasmtime | 244.466 | 240.018 | 255.020 | 66.06 | n/a |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.169× | 1.126× | 0.292× | 0.685× |
| jsonc | 0.410× | 0.765× | 0.460× | 0.845× |
| tsdoc | 0.518× | 0.719× | 0.498× | 0.831× |
| date-fns | 0.695× | 0.718× | 0.528× | 0.754× |
| locales | 0.809× | 0.736× | 0.592× | 0.798× |
| Geometric mean | 0.588× | 0.734× | 0.517× | 0.806× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 35.577 | 1.000× | 34.01 |
| blood-tsrs | 54.577 | 1.534× | 36.72 |
| wasmer | 92.828 | 2.609× | 70.99 |
| wasmtime | 74.347 | 2.090× | 45.55 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | blood-tsrs | 5.0 | 2.0 | 7.0 | 5.5 |
| jsonc | wasmer | 5.0 | 2.0 | 8.0 | 6.0 |
| jsonc | wasmtime | 6.0 | 3.0 | 9.5 | 7.0 |
| tsdoc | native | 7.0 | 2.0 | 9.0 | 10.0 |
| tsdoc | blood-tsrs | 8.0 | 2.5 | 11.0 | 16.0 |
| tsdoc | wasmer | 10.0 | 3.0 | 14.0 | 20.5 |
| tsdoc | wasmtime | 11.0 | 4.0 | 15.0 | 24.0 |
| date-fns | native | 21.0 | 6.0 | 27.0 | 22.0 |
| date-fns | blood-tsrs | 33.0 | 10.0 | 43.0 | 35.0 |
| date-fns | wasmer | 36.0 | 13.5 | 50.0 | 43.0 |
| date-fns | wasmtime | 43.0 | 16.0 | 59.0 | 52.0 |
| locales | native | 32.0 | 10.0 | 42.0 | 59.0 |
| locales | blood-tsrs | 53.0 | 15.0 | 68.5 | 103.0 |
| locales | wasmer | 56.0 | 16.0 | 72.5 | 122.0 |
| locales | wasmtime | 65.0 | 24.0 | 89.0 | 147.0 |
