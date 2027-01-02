## --noCheck on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.213 | 1.623 | 2.749 | 8.42 | 1.43 |
| startup | blood-tsrs | 3.956 | 3.361 | 4.564 | 17.47 | 4.10 |
| startup | wasmer | 25.734 | 24.087 | 29.169 | 60.35 | 59.88 |
| startup | wasmtime | 3.617 | 2.732 | 4.956 | 25.69 | 9.99 |
| jsonc | native | 7.578 | 6.319 | 8.795 | 16.03 | 27.13 |
| jsonc | blood-tsrs | 10.327 | 8.481 | 12.724 | 26.93 | 48.90 |
| jsonc | wasmer | 34.155 | 32.281 | 38.417 | 60.29 | 119.57 |
| jsonc | wasmtime | 11.687 | 9.929 | 14.797 | 28.91 | 83.78 |
| tsdoc | native | 9.676 | 8.457 | 12.809 | 16.52 | 44.23 |
| tsdoc | blood-tsrs | 14.895 | 13.090 | 16.511 | 28.39 | 80.24 |
| tsdoc | wasmer | 38.380 | 36.481 | 44.114 | 60.35 | 158.09 |
| tsdoc | wasmtime | 16.943 | 15.515 | 20.079 | 30.39 | 130.91 |
| date-fns | native | 27.880 | 26.564 | 34.643 | 39.11 | 170.05 |
| date-fns | blood-tsrs | 39.499 | 38.157 | 48.035 | 37.97 | 310.49 |
| date-fns | wasmer | 69.160 | 67.208 | 86.081 | 70.64 | 461.81 |
| date-fns | wasmtime | 51.974 | 50.050 | 66.731 | 49.37 | 498.10 |
| locales | native | 38.754 | 37.406 | 52.864 | 47.28 | 254.79 |
| locales | blood-tsrs | 57.852 | 56.971 | 66.490 | 44.62 | 469.36 |
| locales | wasmer | 88.188 | 86.226 | 97.209 | 80.31 | 660.71 |
| locales | wasmtime | 76.991 | 73.158 | 90.731 | 58.32 | 737.11 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.154× | 1.094× | 0.289× | 0.680× |
| jsonc | 0.302× | 0.884× | 0.447× | 0.931× |
| tsdoc | 0.388× | 0.879× | 0.470× | 0.934× |
| date-fns | 0.571× | 0.760× | 0.538× | 0.769× |
| locales | 0.656× | 0.751× | 0.556× | 0.765× |
| Geometric mean | 0.458× | 0.816× | 0.500× | 0.846× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 16.777 | 1.000× | 26.45 |
| blood-tsrs | 24.349 | 1.451× | 33.74 |
| wasmer | 53.175 | 3.169× | 67.41 |
| wasmtime | 29.835 | 1.778× | 39.88 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.5 | 1.0 | 4.5 | 0.0 |
| jsonc | blood-tsrs | 4.0 | 1.5 | 5.0 | 0.0 |
| jsonc | wasmer | 5.0 | 2.0 | 7.0 | 0.0 |
| jsonc | wasmtime | 5.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | native | 5.0 | 2.0 | 7.0 | 0.0 |
| tsdoc | blood-tsrs | 8.0 | 3.0 | 10.5 | 0.0 |
| tsdoc | wasmer | 8.0 | 3.0 | 11.0 | 0.0 |
| tsdoc | wasmtime | 10.0 | 3.0 | 13.0 | 0.0 |
| date-fns | native | 18.0 | 7.0 | 24.0 | 0.0 |
| date-fns | blood-tsrs | 26.0 | 8.0 | 34.0 | 0.0 |
| date-fns | wasmer | 30.0 | 11.0 | 41.0 | 0.0 |
| date-fns | wasmtime | 34.0 | 13.0 | 47.0 | 0.0 |
| locales | native | 26.0 | 9.0 | 35.0 | 0.0 |
| locales | blood-tsrs | 39.0 | 12.0 | 51.0 | 0.0 |
| locales | wasmer | 44.0 | 15.0 | 59.5 | 0.0 |
| locales | wasmtime | 52.0 | 19.0 | 72.0 | 0.0 |
