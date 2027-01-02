## Full check on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.607 | 1.394 | 1.853 | 7.38 | 1.04 |
| startup | blood-tsrs | 2.485 | 2.259 | 2.688 | 15.43 | 3.99 |
| startup | wasmer | 18.393 | 17.743 | 19.713 | 55.18 | 77.65 |
| startup | wasmtime | 2.599 | 2.264 | 2.765 | 22.45 | 8.26 |
| jsonc | native | 7.828 | 7.252 | 9.380 | 16.61 | 43.40 |
| jsonc | blood-tsrs | 10.688 | 10.143 | 12.560 | 25.54 | 78.35 |
| jsonc | wasmer | 28.036 | 27.541 | 29.178 | 55.53 | 170.22 |
| jsonc | wasmtime | 14.014 | 13.532 | 14.291 | 27.69 | 119.43 |
| tsdoc | native | 14.222 | 13.607 | 15.178 | 24.65 | 98.63 |
| tsdoc | blood-tsrs | 20.692 | 20.204 | 20.997 | 27.41 | 177.38 |
| tsdoc | wasmer | 40.648 | 39.985 | 42.967 | 56.23 | 289.75 |
| tsdoc | wasmtime | 28.366 | 28.182 | 30.494 | 31.62 | 262.71 |
| date-fns | native | 36.766 | 35.374 | 37.346 | 43.39 | 275.76 |
| date-fns | blood-tsrs | 54.602 | 54.075 | 55.188 | 38.98 | 495.99 |
| date-fns | wasmer | 79.734 | 78.917 | 82.724 | 73.61 | 704.30 |
| date-fns | wasmtime | 76.610 | 75.764 | 79.639 | 50.31 | 754.26 |
| locales | native | 68.184 | 67.448 | 69.475 | 55.59 | 649.75 |
| locales | blood-tsrs | 111.329 | 110.675 | 112.071 | 50.64 | 1147.78 |
| locales | wasmer | 147.495 | 146.646 | 149.719 | 84.57 | 1471.64 |
| locales | wasmtime | 159.915 | 158.949 | 163.669 | 61.69 | 1661.66 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.135× | 0.956× | 0.280× | 0.687× |
| jsonc | 0.381× | 0.763× | 0.460× | 0.922× |
| tsdoc | 0.509× | 0.729× | 0.487× | 0.867× |
| date-fns | 0.685× | 0.713× | 0.530× | 0.775× |
| locales | 0.755× | 0.696× | 0.599× | 0.821× |
| Geometric mean | 0.563× | 0.725× | 0.516× | 0.844× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 22.985 | 1.000× | 31.52 |
| blood-tsrs | 34.051 | 1.481× | 34.29 |
| wasmer | 60.505 | 2.632× | 66.40 |
| wasmtime | 46.977 | 2.044× | 40.60 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 3.0 |
| jsonc | blood-tsrs | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasmer | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasmtime | 4.0 | 2.0 | 6.0 | 5.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | blood-tsrs | 5.0 | 1.0 | 6.0 | 11.0 |
| tsdoc | wasmer | 6.0 | 2.0 | 8.0 | 13.0 |
| tsdoc | wasmtime | 7.0 | 3.0 | 10.0 | 15.0 |
| date-fns | native | 15.0 | 4.0 | 19.0 | 15.0 |
| date-fns | blood-tsrs | 21.0 | 5.0 | 26.0 | 23.0 |
| date-fns | wasmer | 23.5 | 8.0 | 31.0 | 28.0 |
| date-fns | wasmtime | 29.0 | 10.0 | 39.0 | 33.0 |
| locales | native | 21.0 | 5.0 | 26.0 | 38.0 |
| locales | blood-tsrs | 33.0 | 8.0 | 41.0 | 65.0 |
| locales | wasmer | 35.0 | 11.0 | 46.0 | 82.0 |
| locales | wasmtime | 43.0 | 15.0 | 58.0 | 97.0 |
