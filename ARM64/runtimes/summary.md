## Full check on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.553 | 2.120 | 2.945 | 7.38 | 1.04 |
| startup | blood-tsrs | 3.859 | 3.526 | 4.486 | 15.29 | 3.99 |
| startup | wasmer | 27.119 | 26.057 | 28.591 | 55.18 | 77.65 |
| startup | wasmtime | 3.840 | 3.374 | 4.108 | 22.45 | 8.26 |
| jsonc | native | 11.335 | 10.402 | 12.036 | 16.61 | 43.40 |
| jsonc | blood-tsrs | 15.802 | 15.313 | 16.060 | 25.59 | 78.44 |
| jsonc | wasmer | 40.038 | 39.266 | 41.203 | 55.53 | 170.22 |
| jsonc | wasmtime | 19.857 | 18.868 | 20.277 | 28.41 | 119.43 |
| tsdoc | native | 22.167 | 20.785 | 23.942 | 25.83 | 98.63 |
| tsdoc | blood-tsrs | 32.468 | 31.356 | 33.349 | 27.90 | 177.60 |
| tsdoc | wasmer | 60.775 | 59.531 | 62.597 | 56.23 | 289.75 |
| tsdoc | wasmtime | 42.754 | 42.004 | 43.362 | 31.68 | 262.71 |
| date-fns | native | 55.185 | 53.138 | 56.824 | 43.39 | 275.76 |
| date-fns | blood-tsrs | 88.061 | 87.184 | 89.202 | 39.04 | 499.18 |
| date-fns | wasmer | 123.915 | 121.793 | 129.371 | 73.61 | 704.30 |
| date-fns | wasmtime | 119.568 | 116.678 | 120.991 | 50.26 | 754.26 |
| locales | native | 113.421 | 112.117 | 115.522 | 55.60 | 649.75 |
| locales | blood-tsrs | 186.463 | 185.073 | 187.870 | 50.62 | 1152.59 |
| locales | wasmer | 238.896 | 235.716 | 240.989 | 84.57 | 1471.64 |
| locales | wasmtime | 253.963 | 250.727 | 257.420 | 61.65 | 1661.66 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.142× | 1.005× | 0.277× | 0.681× |
| jsonc | 0.395× | 0.796× | 0.461× | 0.901× |
| tsdoc | 0.534× | 0.759× | 0.496× | 0.881× |
| date-fns | 0.711× | 0.736× | 0.530× | 0.777× |
| locales | 0.781× | 0.734× | 0.599× | 0.821× |
| Geometric mean | 0.585× | 0.756× | 0.519× | 0.843× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 35.413 | 1.000× | 31.90 |
| blood-tsrs | 53.874 | 1.521× | 34.47 |
| wasmer | 92.126 | 2.602× | 66.40 |
| wasmtime | 71.255 | 2.012× | 40.87 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | blood-tsrs | 4.0 | 1.0 | 5.0 | 6.0 |
| jsonc | wasmer | 5.0 | 2.0 | 7.0 | 6.0 |
| jsonc | wasmtime | 6.0 | 2.0 | 8.0 | 7.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | blood-tsrs | 8.0 | 2.0 | 10.0 | 17.5 |
| tsdoc | wasmer | 10.0 | 3.0 | 13.0 | 20.0 |
| tsdoc | wasmtime | 11.0 | 4.0 | 15.0 | 24.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | blood-tsrs | 33.0 | 8.0 | 41.0 | 40.0 |
| date-fns | wasmer | 39.0 | 11.0 | 50.0 | 44.0 |
| date-fns | wasmtime | 43.0 | 14.0 | 57.0 | 56.0 |
| locales | native | 31.0 | 8.0 | 39.0 | 70.0 |
| locales | blood-tsrs | 51.0 | 12.0 | 63.0 | 115.0 |
| locales | wasmer | 63.0 | 15.0 | 79.0 | 130.0 |
| locales | wasmtime | 67.5 | 22.0 | 89.5 | 156.0 |
