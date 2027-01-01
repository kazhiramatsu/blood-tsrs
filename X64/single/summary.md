## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.110 | 1.836 | 2.939 | 8.35 | n/a |
| startup | npm | 3.996 | 3.090 | 5.556 | 17.15 | n/a |
| startup | simd128 | 3.738 | 3.181 | 5.237 | 17.14 | n/a |
| jsonc | native | 12.651 | 11.197 | 17.168 | 17.43 | n/a |
| jsonc | npm | 17.287 | 16.038 | 24.388 | 27.68 | n/a |
| jsonc | simd128 | 18.153 | 15.797 | 24.257 | 27.76 | n/a |
| tsdoc | native | 23.900 | 22.892 | 33.043 | 28.77 | n/a |
| tsdoc | npm | 33.554 | 31.892 | 45.200 | 30.13 | n/a |
| tsdoc | simd128 | 34.472 | 31.622 | 40.811 | 30.05 | n/a |
| date-fns | native | 59.965 | 57.267 | 67.723 | 46.01 | n/a |
| date-fns | npm | 87.158 | 84.246 | 97.690 | 41.05 | n/a |
| date-fns | simd128 | 85.050 | 82.392 | 96.210 | 41.10 | n/a |
| locales | native | 119.708 | 115.817 | 136.039 | 58.09 | n/a |
| locales | npm | 185.469 | 182.251 | 198.986 | 52.59 | n/a |
| locales | simd128 | 183.893 | 181.336 | 191.440 | 52.64 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.935× | 1.894× | 1.772× |
| jsonc | 1.050× | 1.366× | 1.435× |
| tsdoc | 1.027× | 1.404× | 1.442× |
| date-fns | 0.976× | 1.453× | 1.418× |
| locales | 0.992× | 1.549× | 1.536× |
| Geometric mean | 1.011× | 1.442× | 1.457× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 22/36 | 0.9673× | 0.9996× |
| jsonc | 18/36 | 0.9930× | 1.0030× |
| tsdoc | 18/36 | 0.9956× | 0.9972× |
| date-fns | 30/36 | 0.9777× | 1.0010× |
| locales | 25/36 | 0.9907× | 1.0009× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.10 | 4.11 | 1.003× |
| jsonc | 86.61 | 83.59 | 0.965× |
| tsdoc | 198.57 | 194.31 | 0.979× |
| date-fns | 554.71 | 536.51 | 0.967× |
| locales | 1285.74 | 1266.78 | 0.985× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 6.0 | 4.0 |
| jsonc | npm | 5.0 | 2.0 | 7.0 | 6.0 |
| jsonc | simd128 | 5.0 | 2.0 | 7.0 | 6.0 |
| tsdoc | native | 7.0 | 2.0 | 9.0 | 11.0 |
| tsdoc | npm | 9.0 | 3.0 | 12.0 | 17.0 |
| tsdoc | simd128 | 10.0 | 3.0 | 13.0 | 17.0 |
| date-fns | native | 23.0 | 7.5 | 31.0 | 24.0 |
| date-fns | npm | 34.0 | 9.0 | 43.0 | 36.0 |
| date-fns | simd128 | 32.0 | 9.0 | 42.0 | 36.0 |
| locales | native | 34.0 | 10.0 | 44.0 | 70.0 |
| locales | npm | 52.0 | 14.0 | 66.0 | 111.0 |
| locales | simd128 | 49.0 | 14.0 | 63.0 | 112.0 |
