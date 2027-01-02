## --noCheck on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.880 | 2.272 | 3.555 | 8.35 | n/a |
| startup | blood-tsrs | 5.112 | 3.891 | 6.698 | 17.59 | n/a |
| startup | wasmer | 29.226 | 26.910 | 39.052 | 60.30 | n/a |
| startup | wasmtime | 4.226 | 3.365 | 10.734 | 25.69 | n/a |
| jsonc | native | 8.577 | 7.478 | 10.227 | 16.04 | n/a |
| jsonc | blood-tsrs | 12.074 | 10.059 | 14.567 | 26.85 | n/a |
| jsonc | wasmer | 36.824 | 34.676 | 41.231 | 60.31 | n/a |
| jsonc | wasmtime | 14.293 | 13.350 | 18.543 | 28.92 | n/a |
| tsdoc | native | 12.104 | 10.495 | 20.786 | 16.50 | n/a |
| tsdoc | blood-tsrs | 18.621 | 16.197 | 20.477 | 28.42 | n/a |
| tsdoc | wasmer | 42.345 | 40.618 | 49.049 | 60.30 | n/a |
| tsdoc | wasmtime | 21.566 | 19.487 | 27.394 | 33.88 | n/a |
| date-fns | native | 31.808 | 29.643 | 34.940 | 39.11 | n/a |
| date-fns | blood-tsrs | 50.061 | 49.274 | 58.620 | 38.00 | n/a |
| date-fns | wasmer | 79.903 | 77.944 | 93.459 | 75.13 | n/a |
| date-fns | wasmtime | 66.819 | 65.139 | 81.557 | 51.91 | n/a |
| locales | native | 47.338 | 45.031 | 60.400 | 48.14 | n/a |
| locales | blood-tsrs | 76.483 | 74.818 | 83.067 | 44.69 | n/a |
| locales | wasmer | 104.006 | 98.865 | 118.024 | 80.33 | n/a |
| locales | wasmtime | 95.141 | 93.801 | 107.660 | 58.36 | n/a |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.175× | 1.210× | 0.292× | 0.684× |
| jsonc | 0.328× | 0.845× | 0.445× | 0.928× |
| tsdoc | 0.440× | 0.863× | 0.471× | 0.839× |
| date-fns | 0.627× | 0.749× | 0.506× | 0.732× |
| locales | 0.735× | 0.804× | 0.556× | 0.766× |
| Geometric mean | 0.508× | 0.814× | 0.493× | 0.813× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 19.884 | 1.000× | 26.57 |
| blood-tsrs | 30.460 | 1.532× | 33.74 |
| wasmer | 59.998 | 3.017× | 68.45 |
| wasmtime | 37.415 | 1.882× | 41.51 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | blood-tsrs | 4.5 | 2.0 | 7.0 | 0.0 |
| jsonc | wasmer | 6.0 | 3.0 | 8.0 | 0.0 |
| jsonc | wasmtime | 6.0 | 3.0 | 10.0 | 0.0 |
| tsdoc | native | 7.0 | 2.0 | 9.0 | 0.0 |
| tsdoc | blood-tsrs | 9.0 | 3.0 | 12.0 | 0.0 |
| tsdoc | wasmer | 10.0 | 3.0 | 13.0 | 0.0 |
| tsdoc | wasmtime | 12.0 | 4.0 | 16.0 | 0.0 |
| date-fns | native | 22.0 | 6.0 | 28.0 | 0.0 |
| date-fns | blood-tsrs | 33.0 | 10.0 | 43.0 | 0.0 |
| date-fns | wasmer | 36.0 | 14.0 | 51.0 | 0.0 |
| date-fns | wasmtime | 44.0 | 16.0 | 61.0 | 0.0 |
| locales | native | 32.0 | 10.0 | 42.0 | 0.0 |
| locales | blood-tsrs | 53.0 | 15.0 | 69.0 | 0.0 |
| locales | wasmer | 57.5 | 17.0 | 74.0 | 0.0 |
| locales | wasmtime | 65.0 | 24.0 | 89.0 | 0.0 |
