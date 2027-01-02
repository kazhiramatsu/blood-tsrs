## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.333 | 1.169 | 1.476 | 7.38 | 1.04 |
| startup | npm | 2.150 | 2.011 | 2.240 | 15.03 | 3.99 |
| startup | simd128 | 2.166 | 2.030 | 2.382 | 15.08 | 4.00 |
| jsonc | native | 4.712 | 4.267 | 6.414 | 15.42 | 25.03 |
| jsonc | npm | 6.228 | 5.947 | 6.631 | 22.10 | 45.29 |
| jsonc | simd128 | 6.089 | 5.766 | 6.404 | 22.28 | 43.12 |
| tsdoc | native | 6.559 | 6.057 | 8.308 | 15.84 | 41.17 |
| tsdoc | npm | 9.075 | 8.850 | 9.891 | 25.61 | 74.05 |
| tsdoc | simd128 | 8.872 | 8.698 | 9.347 | 26.02 | 71.03 |
| date-fns | native | 19.885 | 19.093 | 24.446 | 36.86 | 159.81 |
| date-fns | npm | 29.291 | 28.977 | 29.990 | 35.76 | 285.97 |
| date-fns | simd128 | 28.327 | 27.976 | 29.192 | 35.92 | 273.50 |
| locales | native | 27.104 | 25.885 | 31.624 | 43.95 | 239.61 |
| locales | npm | 43.806 | 43.379 | 45.762 | 42.18 | 431.44 |
| locales | simd128 | 42.666 | 41.835 | 44.086 | 42.46 | 416.83 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.007× | 1.614× | 1.625× |
| jsonc | 0.978× | 1.322× | 1.292× |
| tsdoc | 0.978× | 1.384× | 1.353× |
| date-fns | 0.967× | 1.473× | 1.425× |
| locales | 0.974× | 1.616× | 1.574× |
| Geometric mean | 0.974× | 1.444× | 1.407× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 12/36 | 1.0171× | 1.0030× |
| jsonc | 27/36 | 0.9777× | 1.0081× |
| tsdoc | 30/36 | 0.9768× | 1.0162× |
| date-fns | 36/36 | 0.9658× | 1.0044× |
| locales | 34/36 | 0.9676× | 1.0067× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.99 | 4.00 | 1.002× |
| jsonc | 45.29 | 43.12 | 0.952× |
| tsdoc | 74.05 | 71.03 | 0.959× |
| date-fns | 285.97 | 273.50 | 0.956× |
| locales | 431.44 | 416.83 | 0.966× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 0.0 |
| jsonc | npm | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | simd128 | 2.0 | 1.0 | 3.0 | 0.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | npm | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | simd128 | 5.0 | 1.0 | 6.0 | 0.0 |
| date-fns | native | 14.0 | 4.0 | 18.0 | 0.0 |
| date-fns | npm | 20.0 | 5.0 | 25.0 | 0.0 |
| date-fns | simd128 | 19.0 | 5.0 | 24.0 | 0.0 |
| locales | native | 20.0 | 5.0 | 25.0 | 0.0 |
| locales | npm | 32.0 | 8.0 | 40.0 | 0.0 |
| locales | simd128 | 30.0 | 8.0 | 38.0 | 0.0 |
