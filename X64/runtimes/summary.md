## Full check on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.991 | 2.376 | 3.789 | 8.35 | n/a |
| startup | blood-tsrs | 4.765 | 3.728 | 5.760 | 17.44 | n/a |
| startup | wasmer | 28.438 | 27.346 | 31.149 | 60.29 | n/a |
| startup | wasmtime | 4.633 | 3.815 | 5.557 | 25.70 | n/a |
| jsonc | native | 12.480 | 10.383 | 14.284 | 17.43 | n/a |
| jsonc | blood-tsrs | 16.927 | 15.272 | 20.029 | 27.77 | n/a |
| jsonc | wasmer | 39.906 | 38.336 | 46.135 | 60.30 | n/a |
| jsonc | wasmtime | 20.325 | 18.999 | 25.481 | 32.84 | n/a |
| tsdoc | native | 21.212 | 18.652 | 26.083 | 28.76 | n/a |
| tsdoc | blood-tsrs | 29.890 | 27.458 | 35.831 | 30.13 | n/a |
| tsdoc | wasmer | 55.527 | 53.045 | 65.117 | 60.51 | n/a |
| tsdoc | wasmtime | 39.413 | 36.870 | 47.433 | 35.83 | n/a |
| date-fns | native | 51.609 | 47.740 | 60.158 | 46.04 | n/a |
| date-fns | blood-tsrs | 77.849 | 74.549 | 124.290 | 41.05 | n/a |
| date-fns | wasmer | 106.732 | 100.794 | 112.890 | 78.11 | n/a |
| date-fns | wasmtime | 96.122 | 92.789 | 118.947 | 54.70 | n/a |
| locales | native | 93.601 | 88.102 | 104.126 | 58.11 | n/a |
| locales | blood-tsrs | 147.278 | 142.980 | 177.674 | 52.57 | n/a |
| locales | wasmer | 180.482 | 174.979 | 202.648 | 89.03 | n/a |
| locales | wasmtime | 190.193 | 182.258 | 249.898 | 66.07 | n/a |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.168× | 1.028× | 0.289× | 0.679× |
| jsonc | 0.424× | 0.833× | 0.461× | 0.846× |
| tsdoc | 0.538× | 0.758× | 0.498× | 0.841× |
| date-fns | 0.729× | 0.810× | 0.526× | 0.751× |
| locales | 0.816× | 0.774× | 0.590× | 0.796× |
| Geometric mean | 0.607× | 0.793× | 0.517× | 0.807× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 33.628 | 1.000× | 34.03 |
| blood-tsrs | 49.076 | 1.459× | 36.66 |
| wasmer | 80.829 | 2.404× | 70.97 |
| wasmtime | 61.862 | 1.840× | 45.41 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 3.0 |
| jsonc | blood-tsrs | 4.0 | 2.0 | 6.0 | 5.0 |
| jsonc | wasmer | 4.5 | 2.0 | 7.0 | 6.0 |
| jsonc | wasmtime | 6.0 | 3.0 | 8.5 | 6.0 |
| tsdoc | native | 5.0 | 2.0 | 7.0 | 9.0 |
| tsdoc | blood-tsrs | 7.0 | 3.0 | 10.0 | 13.0 |
| tsdoc | wasmer | 8.0 | 4.0 | 11.0 | 16.5 |
| tsdoc | wasmtime | 9.0 | 4.0 | 13.0 | 20.0 |
| date-fns | native | 19.0 | 7.0 | 26.0 | 21.0 |
| date-fns | blood-tsrs | 31.0 | 10.0 | 41.0 | 30.0 |
| date-fns | wasmer | 30.0 | 13.0 | 44.0 | 34.0 |
| date-fns | wasmtime | 35.0 | 14.5 | 49.5 | 40.0 |
| locales | native | 27.0 | 10.0 | 37.0 | 49.5 |
| locales | blood-tsrs | 47.0 | 14.0 | 61.0 | 78.0 |
| locales | wasmer | 45.5 | 14.0 | 60.0 | 91.0 |
| locales | wasmtime | 50.0 | 20.0 | 70.5 | 107.0 |
