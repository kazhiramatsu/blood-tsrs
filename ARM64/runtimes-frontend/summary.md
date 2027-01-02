## --noCheck on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.469 | 1.355 | 1.548 | 7.38 | 1.04 |
| startup | blood-tsrs | 2.292 | 2.071 | 2.390 | 15.03 | 3.99 |
| startup | wasmer | 16.975 | 16.189 | 18.032 | 55.19 | 77.65 |
| startup | wasmtime | 2.252 | 2.143 | 2.455 | 22.45 | 8.26 |
| jsonc | native | 4.897 | 4.483 | 6.025 | 15.42 | 25.03 |
| jsonc | blood-tsrs | 6.369 | 6.150 | 6.623 | 22.59 | 45.29 |
| jsonc | wasmer | 21.988 | 21.481 | 25.704 | 55.27 | 133.22 |
| jsonc | wasmtime | 8.388 | 8.033 | 10.013 | 25.40 | 74.48 |
| tsdoc | native | 6.834 | 6.369 | 8.900 | 15.84 | 41.17 |
| tsdoc | blood-tsrs | 9.362 | 9.051 | 9.572 | 25.60 | 74.05 |
| tsdoc | wasmer | 25.648 | 25.149 | 30.641 | 55.32 | 169.06 |
| tsdoc | wasmtime | 12.430 | 12.069 | 12.599 | 26.77 | 117.46 |
| date-fns | native | 20.266 | 19.168 | 20.634 | 36.64 | 159.80 |
| date-fns | blood-tsrs | 29.933 | 29.226 | 30.224 | 35.70 | 285.97 |
| date-fns | wasmer | 49.159 | 48.241 | 53.870 | 65.97 | 451.21 |
| date-fns | wasmtime | 41.710 | 41.228 | 42.490 | 45.10 | 451.15 |
| locales | native | 27.254 | 26.668 | 28.298 | 42.54 | 239.48 |
| locales | blood-tsrs | 44.741 | 43.899 | 45.439 | 42.12 | 431.44 |
| locales | wasmer | 64.192 | 63.425 | 65.224 | 75.81 | 634.43 |
| locales | wasmtime | 61.236 | 60.248 | 61.642 | 53.93 | 667.66 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.135× | 1.018× | 0.272× | 0.670× |
| jsonc | 0.290× | 0.759× | 0.409× | 0.890× |
| tsdoc | 0.365× | 0.753× | 0.463× | 0.956× |
| date-fns | 0.609× | 0.718× | 0.541× | 0.792× |
| locales | 0.697× | 0.731× | 0.556× | 0.781× |
| Geometric mean | 0.460× | 0.740× | 0.488× | 0.852× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 11.660 | 1.000× | 24.84 |
| blood-tsrs | 16.810 | 1.442× | 30.54 |
| wasmer | 36.524 | 3.132× | 62.53 |
| wasmtime | 22.716 | 1.948× | 35.86 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 0.0 |
| jsonc | blood-tsrs | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | wasmer | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | wasmtime | 4.0 | 2.0 | 6.0 | 0.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | blood-tsrs | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | wasmer | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | wasmtime | 7.0 | 3.0 | 10.0 | 0.0 |
| date-fns | native | 14.0 | 4.0 | 18.0 | 0.0 |
| date-fns | blood-tsrs | 21.0 | 5.0 | 26.0 | 0.0 |
| date-fns | wasmer | 23.0 | 7.0 | 30.0 | 0.0 |
| date-fns | wasmtime | 28.0 | 10.0 | 38.0 | 0.0 |
| locales | native | 20.0 | 5.0 | 25.0 | 0.0 |
| locales | blood-tsrs | 32.0 | 8.0 | 40.0 | 0.0 |
| locales | wasmer | 35.0 | 10.0 | 45.0 | 0.0 |
| locales | wasmtime | 42.0 | 15.0 | 57.0 | 0.0 |
