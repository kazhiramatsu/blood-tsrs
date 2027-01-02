## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.341 | 1.162 | 2.172 | 7.38 | 1.04 |
| startup | npm | 2.174 | 1.991 | 2.382 | 15.03 | 3.99 |
| startup | simd128 | 2.154 | 1.995 | 2.364 | 15.08 | 4.00 |
| jsonc | native | 7.274 | 6.683 | 7.717 | 16.87 | 43.45 |
| jsonc | npm | 9.909 | 9.602 | 10.448 | 25.67 | 78.41 |
| jsonc | simd128 | 9.706 | 9.476 | 10.231 | 25.82 | 76.17 |
| tsdoc | native | 13.924 | 12.987 | 17.649 | 25.96 | 98.69 |
| tsdoc | npm | 19.990 | 19.642 | 20.717 | 28.02 | 177.46 |
| tsdoc | simd128 | 19.620 | 19.226 | 20.105 | 27.66 | 174.29 |
| date-fns | native | 34.595 | 33.682 | 35.856 | 43.64 | 275.88 |
| date-fns | npm | 52.594 | 52.245 | 53.295 | 39.30 | 496.32 |
| date-fns | simd128 | 51.208 | 50.763 | 52.129 | 39.39 | 483.01 |
| locales | native | 65.832 | 65.196 | 66.537 | 55.60 | 649.75 |
| locales | npm | 109.240 | 108.608 | 110.489 | 50.71 | 1148.21 |
| locales | simd128 | 107.657 | 106.996 | 108.471 | 50.99 | 1133.50 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.991× | 1.621× | 1.606× |
| jsonc | 0.980× | 1.362× | 1.334× |
| tsdoc | 0.982× | 1.436× | 1.409× |
| date-fns | 0.974× | 1.520× | 1.480× |
| locales | 0.986× | 1.659× | 1.635× |
| Geometric mean | 0.980× | 1.490× | 1.461× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 20/36 | 0.9936× | 1.0031× |
| jsonc | 25/36 | 0.9798× | 1.0057× |
| tsdoc | 31/36 | 0.9780× | 0.9871× |
| date-fns | 36/36 | 0.9734× | 1.0024× |
| locales | 36/36 | 0.9847× | 1.0056× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.99 | 4.00 | 1.002× |
| jsonc | 78.41 | 76.17 | 0.971× |
| tsdoc | 177.46 | 174.29 | 0.982× |
| date-fns | 496.32 | 483.01 | 0.973× |
| locales | 1148.21 | 1133.50 | 0.987× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 2.0 |
| jsonc | npm | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | simd128 | 2.5 | 1.0 | 3.5 | 4.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | npm | 5.0 | 1.0 | 6.0 | 11.0 |
| tsdoc | simd128 | 5.0 | 1.0 | 6.0 | 11.0 |
| date-fns | native | 14.0 | 4.0 | 18.0 | 14.0 |
| date-fns | npm | 20.0 | 5.0 | 25.0 | 23.0 |
| date-fns | simd128 | 19.5 | 5.0 | 24.5 | 23.0 |
| locales | native | 20.0 | 5.0 | 25.0 | 37.0 |
| locales | npm | 32.0 | 8.0 | 40.0 | 64.0 |
| locales | simd128 | 31.0 | 8.0 | 39.0 | 64.0 |
