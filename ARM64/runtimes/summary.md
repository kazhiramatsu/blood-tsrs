## Full check on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.590 | 2.125 | 2.743 | 7.38 | 1.04 |
| startup | blood-tsrs | 3.950 | 3.589 | 4.522 | 15.09 | 3.99 |
| startup | wasmer | 27.618 | 26.822 | 30.692 | 55.18 | 77.65 |
| startup | wasmtime | 3.979 | 3.541 | 4.177 | 22.45 | 8.26 |
| jsonc | native | 11.537 | 10.711 | 12.581 | 16.61 | 43.40 |
| jsonc | blood-tsrs | 15.879 | 15.538 | 16.235 | 25.54 | 78.44 |
| jsonc | wasmer | 40.383 | 39.676 | 43.429 | 55.53 | 170.22 |
| jsonc | wasmtime | 20.041 | 19.682 | 20.413 | 25.92 | 119.43 |
| tsdoc | native | 22.268 | 20.991 | 22.748 | 25.84 | 98.63 |
| tsdoc | blood-tsrs | 31.949 | 31.452 | 32.635 | 27.90 | 177.60 |
| tsdoc | wasmer | 60.370 | 58.817 | 61.461 | 56.23 | 289.75 |
| tsdoc | wasmtime | 42.360 | 41.999 | 45.312 | 31.68 | 262.71 |
| date-fns | native | 55.307 | 53.120 | 57.318 | 43.39 | 275.76 |
| date-fns | blood-tsrs | 86.199 | 85.514 | 87.328 | 39.04 | 499.18 |
| date-fns | wasmer | 121.585 | 117.647 | 123.392 | 73.61 | 704.30 |
| date-fns | wasmtime | 115.690 | 114.833 | 116.639 | 50.26 | 754.26 |
| locales | native | 112.004 | 110.730 | 113.733 | 55.59 | 649.74 |
| locales | blood-tsrs | 180.974 | 178.928 | 183.093 | 50.57 | 1152.59 |
| locales | wasmer | 232.090 | 225.903 | 235.394 | 84.57 | 1471.64 |
| locales | wasmtime | 243.788 | 241.147 | 247.854 | 61.65 | 1661.66 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.143× | 0.993× | 0.274× | 0.672× |
| jsonc | 0.393× | 0.792× | 0.460× | 0.985× |
| tsdoc | 0.529× | 0.754× | 0.496× | 0.880× |
| date-fns | 0.709× | 0.745× | 0.530× | 0.777× |
| locales | 0.780× | 0.742× | 0.598× | 0.820× |
| Geometric mean | 0.582× | 0.758× | 0.519× | 0.862× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 35.518 | 1.000× | 31.90 |
| blood-tsrs | 53.040 | 1.493× | 34.44 |
| wasmer | 91.073 | 2.564× | 66.40 |
| wasmtime | 69.951 | 1.969× | 39.94 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | blood-tsrs | 4.0 | 1.0 | 5.0 | 6.0 |
| jsonc | wasmer | 5.0 | 2.0 | 7.0 | 6.0 |
| jsonc | wasmtime | 6.0 | 3.0 | 8.5 | 7.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | blood-tsrs | 8.0 | 2.0 | 10.0 | 17.0 |
| tsdoc | wasmer | 10.0 | 3.0 | 13.0 | 20.0 |
| tsdoc | wasmtime | 11.0 | 4.0 | 15.0 | 23.5 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | blood-tsrs | 32.0 | 8.0 | 40.0 | 39.0 |
| date-fns | wasmer | 38.0 | 11.0 | 49.0 | 44.0 |
| date-fns | wasmtime | 41.0 | 14.0 | 55.0 | 54.0 |
| locales | native | 30.0 | 8.0 | 38.0 | 68.0 |
| locales | blood-tsrs | 50.0 | 12.0 | 62.0 | 112.0 |
| locales | wasmer | 61.0 | 16.0 | 77.0 | 127.0 |
| locales | wasmtime | 62.0 | 22.0 | 84.0 | 152.0 |
