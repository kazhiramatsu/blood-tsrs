## Full check on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.448 | 1.368 | 2.245 | 7.38 | 1.04 |
| startup | blood-tsrs | 2.287 | 2.094 | 2.471 | 15.03 | 3.99 |
| startup | wasmer | 16.999 | 16.489 | 17.980 | 55.18 | 77.65 |
| startup | wasmtime | 2.279 | 2.103 | 2.472 | 22.45 | 8.26 |
| jsonc | native | 7.456 | 6.904 | 8.239 | 16.87 | 43.45 |
| jsonc | blood-tsrs | 10.216 | 9.829 | 10.535 | 25.47 | 78.41 |
| jsonc | wasmer | 26.510 | 25.724 | 29.796 | 55.53 | 170.22 |
| jsonc | wasmtime | 13.449 | 13.078 | 13.647 | 28.09 | 119.43 |
| tsdoc | native | 13.553 | 13.040 | 14.736 | 19.74 | 98.69 |
| tsdoc | blood-tsrs | 20.319 | 19.518 | 20.727 | 27.56 | 177.46 |
| tsdoc | wasmer | 39.275 | 38.262 | 41.594 | 56.23 | 289.75 |
| tsdoc | wasmtime | 27.857 | 27.481 | 28.436 | 31.62 | 262.71 |
| date-fns | native | 34.817 | 34.163 | 35.286 | 43.40 | 275.77 |
| date-fns | blood-tsrs | 53.126 | 52.415 | 53.588 | 39.24 | 496.32 |
| date-fns | wasmer | 77.439 | 76.864 | 77.961 | 73.61 | 704.30 |
| date-fns | wasmtime | 75.128 | 74.468 | 75.475 | 50.27 | 754.26 |
| locales | native | 65.977 | 65.546 | 66.631 | 55.60 | 649.75 |
| locales | blood-tsrs | 109.924 | 108.977 | 110.344 | 50.71 | 1148.21 |
| locales | wasmer | 145.534 | 144.808 | 146.240 | 84.57 | 1471.64 |
| locales | wasmtime | 158.393 | 157.759 | 158.759 | 61.68 | 1661.66 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.135× | 1.003× | 0.272× | 0.670× |
| jsonc | 0.385× | 0.760× | 0.459× | 0.907× |
| tsdoc | 0.517× | 0.729× | 0.490× | 0.872× |
| date-fns | 0.686× | 0.707× | 0.533× | 0.781× |
| locales | 0.755× | 0.694× | 0.600× | 0.822× |
| Geometric mean | 0.567× | 0.722× | 0.518× | 0.844× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 21.950 | 1.000× | 29.94 |
| blood-tsrs | 33.181 | 1.512× | 34.38 |
| wasmer | 58.528 | 2.666× | 66.40 |
| wasmtime | 45.950 | 2.093× | 40.74 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 2.0 |
| jsonc | blood-tsrs | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasmer | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasmtime | 4.0 | 2.0 | 6.0 | 5.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | blood-tsrs | 5.0 | 1.0 | 6.0 | 11.0 |
| tsdoc | wasmer | 6.0 | 2.0 | 8.0 | 13.0 |
| tsdoc | wasmtime | 7.0 | 3.0 | 10.0 | 15.0 |
| date-fns | native | 14.0 | 4.0 | 18.0 | 14.0 |
| date-fns | blood-tsrs | 21.0 | 5.0 | 26.0 | 23.0 |
| date-fns | wasmer | 23.0 | 7.0 | 30.0 | 28.0 |
| date-fns | wasmtime | 28.0 | 10.0 | 38.0 | 33.0 |
| locales | native | 20.0 | 5.0 | 25.0 | 37.0 |
| locales | blood-tsrs | 32.0 | 8.0 | 40.0 | 64.0 |
| locales | wasmer | 35.0 | 10.0 | 45.0 | 81.0 |
| locales | wasmtime | 42.0 | 15.0 | 57.0 | 96.0 |
