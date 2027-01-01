## --noCheck on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.592 | 2.281 | 2.768 | 7.38 | 1.04 |
| startup | blood-tsrs | 3.951 | 3.529 | 4.083 | 15.09 | 3.99 |
| startup | wasmer | 27.629 | 27.091 | 28.349 | 55.18 | 77.65 |
| startup | wasmtime | 4.024 | 3.668 | 4.284 | 22.45 | 8.26 |
| jsonc | native | 7.669 | 6.921 | 9.639 | 15.29 | 24.97 |
| jsonc | blood-tsrs | 9.978 | 9.648 | 10.377 | 23.57 | 45.34 |
| jsonc | wasmer | 34.150 | 33.554 | 35.101 | 55.27 | 133.22 |
| jsonc | wasmtime | 12.605 | 11.978 | 12.915 | 25.40 | 74.48 |
| tsdoc | native | 10.383 | 9.499 | 11.692 | 15.71 | 41.10 |
| tsdoc | blood-tsrs | 14.537 | 14.126 | 15.082 | 25.53 | 74.24 |
| tsdoc | wasmer | 40.277 | 38.969 | 43.309 | 55.32 | 169.06 |
| tsdoc | wasmtime | 18.816 | 18.439 | 19.035 | 26.77 | 117.46 |
| date-fns | native | 32.188 | 30.003 | 33.807 | 36.61 | 159.68 |
| date-fns | blood-tsrs | 46.986 | 46.472 | 47.789 | 35.63 | 288.91 |
| date-fns | wasmer | 78.209 | 76.227 | 80.131 | 68.00 | 451.21 |
| date-fns | wasmtime | 61.678 | 60.650 | 63.106 | 47.50 | 451.15 |
| locales | native | 44.282 | 43.682 | 45.247 | 45.81 | 239.48 |
| locales | blood-tsrs | 69.360 | 68.555 | 70.662 | 42.05 | 435.88 |
| locales | wasmer | 106.251 | 100.175 | 108.127 | 75.81 | 634.43 |
| locales | wasmtime | 91.181 | 89.799 | 92.304 | 53.91 | 667.66 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.143× | 0.982× | 0.274× | 0.672× |
| jsonc | 0.292× | 0.792× | 0.427× | 0.928× |
| tsdoc | 0.361× | 0.773× | 0.462× | 0.954× |
| date-fns | 0.601× | 0.762× | 0.524× | 0.750× |
| locales | 0.653× | 0.761× | 0.555× | 0.780× |
| Geometric mean | 0.451× | 0.772× | 0.489× | 0.848× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 18.355 | 1.000× | 25.19 |
| blood-tsrs | 26.221 | 1.429× | 30.82 |
| wasmer | 58.145 | 3.168× | 63.01 |
| wasmtime | 33.984 | 1.852× | 36.33 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | blood-tsrs | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | wasmer | 5.0 | 2.0 | 7.0 | 0.0 |
| jsonc | wasmtime | 6.0 | 3.0 | 8.5 | 0.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | blood-tsrs | 8.0 | 2.0 | 10.0 | 0.0 |
| tsdoc | wasmer | 10.0 | 3.0 | 13.0 | 0.0 |
| tsdoc | wasmtime | 11.0 | 4.0 | 15.0 | 0.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 0.0 |
| date-fns | blood-tsrs | 32.0 | 8.0 | 40.0 | 0.0 |
| date-fns | wasmer | 38.0 | 11.0 | 49.0 | 0.0 |
| date-fns | wasmtime | 41.0 | 14.0 | 55.0 | 0.0 |
| locales | native | 31.0 | 8.0 | 39.0 | 0.0 |
| locales | blood-tsrs | 50.0 | 12.0 | 62.0 | 0.0 |
| locales | wasmer | 61.0 | 16.0 | 76.0 | 0.0 |
| locales | wasmtime | 62.0 | 22.0 | 84.0 | 0.0 |
