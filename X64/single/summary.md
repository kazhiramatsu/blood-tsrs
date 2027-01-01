## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.534 | 1.435 | 3.714 | 8.42 | 1.43 |
| startup | npm | 2.645 | 2.279 | 3.749 | 17.39 | 4.10 |
| startup | simd128 | 2.734 | 2.379 | 3.699 | 17.69 | 4.11 |
| jsonc | native | 8.655 | 7.896 | 11.723 | 17.45 | 47.78 |
| jsonc | npm | 12.147 | 11.527 | 16.424 | 27.79 | 86.20 |
| jsonc | simd128 | 12.573 | 11.276 | 16.170 | 27.77 | 83.29 |
| tsdoc | native | 16.035 | 15.552 | 22.088 | 28.87 | 108.44 |
| tsdoc | npm | 23.385 | 22.850 | 33.171 | 30.13 | 197.71 |
| tsdoc | simd128 | 24.054 | 22.623 | 32.085 | 29.96 | 193.49 |
| date-fns | native | 40.856 | 39.595 | 55.216 | 46.03 | 298.58 |
| date-fns | npm | 61.098 | 60.285 | 69.306 | 41.12 | 552.51 |
| date-fns | simd128 | 59.919 | 58.744 | 70.153 | 41.09 | 534.17 |
| locales | native | 84.777 | 80.996 | 93.587 | 58.09 | 705.59 |
| locales | npm | 135.457 | 131.319 | 145.446 | 52.67 | 1280.64 |
| locales | simd128 | 134.372 | 130.977 | 143.987 | 52.63 | 1262.01 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.034× | 1.724× | 1.783× |
| jsonc | 1.035× | 1.403× | 1.453× |
| tsdoc | 1.029× | 1.458× | 1.500× |
| date-fns | 0.981× | 1.495× | 1.467× |
| locales | 0.992× | 1.598× | 1.585× |
| Geometric mean | 1.009× | 1.487× | 1.500× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 14/36 | 1.0139× | 1.0176× |
| jsonc | 18/36 | 1.0003× | 0.9996× |
| tsdoc | 25/36 | 0.9877× | 0.9944× |
| date-fns | 29/36 | 0.9787× | 0.9994× |
| locales | 21/36 | 0.9967× | 0.9992× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.09 | 4.11 | 1.003× |
| jsonc | 86.60 | 83.65 | 0.966× |
| tsdoc | 198.60 | 194.45 | 0.979× |
| date-fns | 554.84 | 536.54 | 0.967× |
| locales | 1286.10 | 1267.60 | 0.986× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | npm | 3.0 | 1.0 | 5.0 | 4.0 |
| jsonc | simd128 | 4.0 | 1.0 | 5.0 | 5.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 8.0 |
| tsdoc | npm | 6.0 | 2.0 | 8.0 | 12.0 |
| tsdoc | simd128 | 6.0 | 2.0 | 8.0 | 12.0 |
| date-fns | native | 16.0 | 5.0 | 21.0 | 18.0 |
| date-fns | npm | 24.0 | 6.0 | 30.0 | 27.0 |
| date-fns | simd128 | 23.0 | 6.0 | 29.0 | 27.0 |
| locales | native | 23.0 | 7.0 | 30.0 | 50.0 |
| locales | npm | 36.0 | 9.0 | 45.0 | 82.0 |
| locales | simd128 | 34.0 | 9.0 | 43.0 | 83.0 |
