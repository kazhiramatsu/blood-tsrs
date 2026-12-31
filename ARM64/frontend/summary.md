## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.222 | 2.030 | 2.713 | 7.38 | 1.04 |
| startup | npm | 3.663 | 3.182 | 3.984 | 15.16 | 3.98 |
| startup | simd128 | 3.748 | 3.351 | 3.941 | 15.34 | 4.00 |
| jsonc | native | 7.284 | 6.722 | 8.436 | 15.29 | 24.97 |
| jsonc | npm | 9.830 | 9.427 | 10.396 | 23.96 | 45.26 |
| jsonc | simd128 | 9.916 | 9.296 | 10.368 | 24.45 | 43.27 |
| tsdoc | native | 10.237 | 8.811 | 11.526 | 15.71 | 41.10 |
| tsdoc | npm | 14.487 | 13.345 | 15.432 | 25.53 | 74.15 |
| tsdoc | simd128 | 14.445 | 13.592 | 15.226 | 25.67 | 71.31 |
| date-fns | native | 30.620 | 28.855 | 33.283 | 36.61 | 159.68 |
| date-fns | npm | 46.519 | 45.587 | 47.249 | 35.63 | 288.53 |
| date-fns | simd128 | 45.545 | 44.817 | 46.101 | 35.63 | 276.79 |
| locales | native | 42.870 | 41.502 | 46.754 | 45.79 | 239.48 |
| locales | npm | 69.059 | 68.005 | 70.295 | 42.05 | 435.41 |
| locales | simd128 | 67.674 | 66.607 | 68.751 | 41.98 | 421.63 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.023× | 1.649× | 1.687× |
| jsonc | 1.009× | 1.349× | 1.361× |
| tsdoc | 0.997× | 1.415× | 1.411× |
| date-fns | 0.979× | 1.519× | 1.487× |
| locales | 0.980× | 1.611× | 1.579× |
| Geometric mean | 0.991× | 1.470× | 1.457× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 14/36 | 1.0150× | 1.0122× |
| jsonc | 17/36 | 1.0050× | 1.0204× |
| tsdoc | 19/36 | 0.9945× | 1.0051× |
| date-fns | 36/36 | 0.9799× | 1.0000× |
| locales | 36/36 | 0.9812× | 0.9983× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.98 | 4.00 | 1.003× |
| jsonc | 45.26 | 43.27 | 0.956× |
| tsdoc | 74.15 | 71.31 | 0.962× |
| date-fns | 288.53 | 276.79 | 0.959× |
| locales | 435.41 | 421.63 | 0.968× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | simd128 | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 0.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 0.0 |
| tsdoc | simd128 | 7.0 | 2.0 | 9.0 | 0.0 |
| date-fns | native | 20.0 | 5.0 | 25.0 | 0.0 |
| date-fns | npm | 32.0 | 8.0 | 40.0 | 0.0 |
| date-fns | simd128 | 31.0 | 8.0 | 39.0 | 0.0 |
| locales | native | 30.0 | 8.0 | 38.0 | 0.0 |
| locales | npm | 50.0 | 12.0 | 62.0 | 0.0 |
| locales | simd128 | 48.0 | 12.0 | 60.0 | 0.0 |
