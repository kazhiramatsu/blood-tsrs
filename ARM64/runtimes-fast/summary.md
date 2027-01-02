## TSRS_FAST=1 on arm64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.447 | 1.341 | 2.862 | 7.38 | 1.04 |
| startup | blood-tsrs | 2.249 | 2.122 | 2.443 | 15.03 | 3.99 |
| startup | wasmer | 16.959 | 16.450 | 19.746 | 55.18 | 77.65 |
| startup | wasmtime | 2.295 | 2.135 | 2.455 | 22.45 | 8.26 |
| jsonc | native | 7.755 | 7.435 | 8.046 | 17.01 | 47.66 |
| jsonc | blood-tsrs | 10.840 | 10.551 | 11.255 | 25.53 | 86.54 |
| jsonc | wasmer | 27.336 | 26.732 | 27.950 | 55.18 | 179.80 |
| jsonc | wasmtime | 14.367 | 14.023 | 14.814 | 25.79 | 130.15 |
| tsdoc | native | 14.255 | 13.354 | 14.989 | 19.80 | 102.46 |
| tsdoc | blood-tsrs | 21.038 | 20.571 | 21.625 | 27.51 | 184.92 |
| tsdoc | wasmer | 39.914 | 39.154 | 40.817 | 56.23 | 298.37 |
| tsdoc | wasmtime | 28.721 | 28.276 | 28.911 | 31.49 | 272.20 |
| date-fns | native | 34.720 | 34.151 | 35.109 | 38.92 | 273.80 |
| date-fns | blood-tsrs | 52.731 | 52.186 | 53.088 | 35.24 | 500.77 |
| date-fns | wasmer | 76.628 | 76.115 | 77.298 | 69.89 | 695.28 |
| date-fns | wasmtime | 73.243 | 72.600 | 73.657 | 46.22 | 739.46 |
| locales | native | 64.613 | 64.122 | 64.957 | 53.43 | 626.99 |
| locales | blood-tsrs | 107.380 | 106.653 | 107.908 | 46.65 | 1118.59 |
| locales | wasmer | 141.437 | 140.760 | 141.974 | 81.53 | 1421.41 |
| locales | wasmtime | 152.185 | 151.797 | 152.720 | 57.63 | 1596.31 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.133× | 0.980× | 0.272× | 0.670× |
| jsonc | 0.397× | 0.755× | 0.463× | 0.990× |
| tsdoc | 0.527× | 0.732× | 0.489× | 0.874× |
| date-fns | 0.688× | 0.720× | 0.504× | 0.762× |
| locales | 0.759× | 0.706× | 0.572× | 0.809× |
| Geometric mean | 0.575× | 0.728× | 0.505× | 0.855× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 22.315 | 1.000× | 28.93 |
| blood-tsrs | 33.710 | 1.511× | 32.78 |
| wasmer | 58.641 | 2.628× | 64.85 |
| wasmtime | 46.310 | 2.075× | 38.35 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 3.0 |
| jsonc | blood-tsrs | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasmer | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | wasmtime | 4.0 | 1.0 | 5.0 | 5.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | blood-tsrs | 5.0 | 1.0 | 6.0 | 11.0 |
| tsdoc | wasmer | 6.0 | 2.0 | 8.0 | 13.0 |
| tsdoc | wasmtime | 7.0 | 2.0 | 9.0 | 15.0 |
| date-fns | native | 14.0 | 3.0 | 17.0 | 14.0 |
| date-fns | blood-tsrs | 21.0 | 4.0 | 25.0 | 23.0 |
| date-fns | wasmer | 24.0 | 5.0 | 29.0 | 28.0 |
| date-fns | wasmtime | 29.0 | 7.0 | 36.0 | 33.0 |
| locales | native | 21.0 | 4.0 | 25.0 | 36.0 |
| locales | blood-tsrs | 33.0 | 6.0 | 39.0 | 62.0 |
| locales | wasmer | 35.0 | 8.0 | 43.0 | 77.0 |
| locales | wasmtime | 43.0 | 12.0 | 55.0 | 92.0 |
