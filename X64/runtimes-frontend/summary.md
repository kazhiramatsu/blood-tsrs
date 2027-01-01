## --noCheck on x64, tsrs 7.1.0

Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood runs with BLOOD_THREADS=1. Blood, Wasmer LLVM and Wasmtime use the same published npm Wasm and compile before timing. All commands run on logical CPU 3.

Each sample includes process startup, loading, initialization, file access and exit. The 24 rounds cover every order once. Startup runs --version and is excluded from the geometric mean. RSS is the process peak in decimal MB. Instruction counts come from the runner when available.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.861 | 1.490 | 2.367 | 8.45 | 1.43 |
| startup | blood-tsrs | 3.130 | 2.467 | 3.582 | 17.44 | 4.10 |
| startup | wasmer | 20.783 | 18.890 | 25.711 | 60.31 | 59.88 |
| startup | wasmtime | 2.853 | 2.420 | 4.047 | 25.71 | 9.99 |
| jsonc | native | 6.782 | 5.680 | 7.849 | 16.02 | 27.13 |
| jsonc | blood-tsrs | 8.687 | 7.563 | 11.090 | 26.67 | 48.86 |
| jsonc | wasmer | 28.946 | 26.367 | 32.641 | 60.30 | 119.56 |
| jsonc | wasmtime | 10.400 | 9.259 | 13.174 | 28.92 | 83.78 |
| tsdoc | native | 8.226 | 7.474 | 10.418 | 16.50 | 44.23 |
| tsdoc | blood-tsrs | 12.247 | 11.081 | 15.359 | 28.20 | 80.34 |
| tsdoc | wasmer | 33.801 | 31.287 | 39.128 | 60.37 | 158.08 |
| tsdoc | wasmtime | 15.235 | 13.971 | 19.342 | 30.40 | 130.91 |
| date-fns | native | 23.911 | 22.441 | 29.452 | 39.10 | 170.05 |
| date-fns | blood-tsrs | 36.917 | 34.542 | 44.887 | 37.86 | 313.14 |
| date-fns | wasmer | 63.823 | 61.019 | 73.594 | 71.16 | 461.80 |
| date-fns | wasmtime | 48.000 | 46.291 | 58.080 | 45.85 | 498.10 |
| locales | native | 34.235 | 31.451 | 45.399 | 44.68 | 254.78 |
| locales | blood-tsrs | 53.392 | 49.719 | 61.833 | 44.39 | 473.60 |
| locales | wasmer | 82.830 | 78.969 | 99.640 | 80.25 | 660.71 |
| locales | wasmtime | 70.767 | 67.688 | 90.672 | 58.36 | 737.11 |

Ratios of medians. Values below 1 favor blood-tsrs.

| Project | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---:|---:|---:|---:|
| startup | 0.151× | 1.097× | 0.289× | 0.678× |
| jsonc | 0.300× | 0.835× | 0.442× | 0.922× |
| tsdoc | 0.362× | 0.804× | 0.467× | 0.928× |
| date-fns | 0.578× | 0.769× | 0.532× | 0.826× |
| locales | 0.645× | 0.754× | 0.553× | 0.761× |
| Geometric mean | 0.449× | 0.790× | 0.497× | 0.856× |

Geometric means of the 4 entry point medians, excluding the separate startup measurement.

| Engine | Time (ms) | Time / native | Peak RSS (MB) |
|---|---:|---:|---:|
| native | 14.619 | 1.000× | 26.06 |
| blood-tsrs | 21.399 | 1.464× | 33.53 |
| wasmer | 47.689 | 3.262× | 67.52 |
| wasmtime | 27.086 | 1.853× | 39.16 |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | blood-tsrs | 4.0 | 2.0 | 6.0 | 0.0 |
| jsonc | wasmer | 5.0 | 2.0 | 7.0 | 0.0 |
| jsonc | wasmtime | 5.0 | 2.0 | 7.5 | 0.0 |
| tsdoc | native | 5.0 | 2.0 | 6.5 | 0.0 |
| tsdoc | blood-tsrs | 7.0 | 2.0 | 9.0 | 0.0 |
| tsdoc | wasmer | 8.0 | 3.0 | 11.0 | 0.0 |
| tsdoc | wasmtime | 9.0 | 3.0 | 12.0 | 0.0 |
| date-fns | native | 16.0 | 5.0 | 21.0 | 0.0 |
| date-fns | blood-tsrs | 25.0 | 7.0 | 32.0 | 0.0 |
| date-fns | wasmer | 28.5 | 10.0 | 39.5 | 0.0 |
| date-fns | wasmtime | 32.0 | 11.0 | 44.0 | 0.0 |
| locales | native | 23.0 | 6.5 | 29.0 | 0.0 |
| locales | blood-tsrs | 37.0 | 9.0 | 47.0 | 0.0 |
| locales | wasmer | 43.0 | 13.5 | 57.0 | 0.0 |
| locales | wasmtime | 47.0 | 16.0 | 63.0 | 0.0 |
