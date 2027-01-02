## TSRS_FAST=1 on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.750 | 2.325 | 5.622 | 8.35 | n/a |
| startup | blood-tsrs | 4.947 | 3.988 | 5.778 | 17.64 | n/a |
| startup | wasmer | 29.485 | 27.688 | 46.040 | 60.30 | n/a |
| startup | wasmtime | 4.164 | 3.609 | 5.930 | 25.70 | n/a |
| jsonc | native | 12.889 | 11.503 | 17.942 | 17.58 | n/a |
| jsonc | blood-tsrs | 19.180 | 17.021 | 22.646 | 27.63 | n/a |
| jsonc | wasmer | 43.613 | 42.283 | 49.738 | 60.30 | n/a |
| jsonc | wasmtime | 23.281 | 21.448 | 28.654 | 32.84 | n/a |
| tsdoc | native | 21.932 | 20.594 | 28.782 | 28.78 | n/a |
| tsdoc | blood-tsrs | 33.443 | 31.866 | 39.584 | 30.04 | n/a |
| tsdoc | wasmer | 63.822 | 61.289 | 73.953 | 60.51 | n/a |
| tsdoc | wasmtime | 45.916 | 44.704 | 58.501 | 36.23 | n/a |
| date-fns | native | 53.904 | 50.712 | 56.637 | 41.70 | n/a |
| date-fns | blood-tsrs | 82.253 | 79.802 | 91.657 | 37.10 | n/a |
| date-fns | wasmer | 121.376 | 118.121 | 128.181 | 74.43 | n/a |
| date-fns | wasmtime | 114.589 | 112.206 | 128.481 | 50.59 | n/a |
| locales | native | 106.105 | 102.653 | 114.185 | 55.89 | n/a |
| locales | blood-tsrs | 174.468 | 169.947 | 190.392 | 48.67 | n/a |
| locales | wasmer | 217.543 | 213.924 | 234.929 | 86.03 | n/a |
| locales | wasmtime | 233.700 | 230.135 | 250.471 | 61.95 | n/a |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.168× | 1.188× | 0.292× | 0.686× |
| jsonc | 0.440× | 0.824× | 0.458× | 0.841× |
| tsdoc | 0.524× | 0.728× | 0.496× | 0.829× |
| date-fns | 0.678× | 0.718× | 0.498× | 0.733× |
| locales | 0.802× | 0.747× | 0.566× | 0.786× |
| Geometric mean | 0.595× | 0.753× | 0.503× | 0.796× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 35.659 | 1.000× | 32.96 |
| blood-tsrs | 55.081 | 1.545× | 34.99 |
| wasmer | 92.590 | 2.597× | 69.52 |
| wasmtime | 73.146 | 2.051× | 43.95 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 3.5 |
| jsonc | blood-tsrs | 5.0 | 1.0 | 6.0 | 5.0 |
| jsonc | wasmer | 5.0 | 1.5 | 7.0 | 7.0 |
| jsonc | wasmtime | 7.0 | 2.0 | 9.0 | 7.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 10.0 |
| tsdoc | blood-tsrs | 8.0 | 2.0 | 10.0 | 16.0 |
| tsdoc | wasmer | 10.0 | 3.0 | 13.0 | 20.0 |
| tsdoc | wasmtime | 11.0 | 3.0 | 14.0 | 24.0 |
| date-fns | native | 22.0 | 4.0 | 26.0 | 22.0 |
| date-fns | blood-tsrs | 32.0 | 6.0 | 39.0 | 35.5 |
| date-fns | wasmer | 37.0 | 9.0 | 46.0 | 45.0 |
| date-fns | wasmtime | 43.0 | 10.0 | 53.0 | 53.0 |
| locales | native | 33.0 | 8.0 | 41.0 | 58.0 |
| locales | blood-tsrs | 52.5 | 12.0 | 64.0 | 100.0 |
| locales | wasmer | 57.5 | 14.0 | 71.5 | 116.0 |
| locales | wasmtime | 65.0 | 18.0 | 83.0 | 141.0 |
