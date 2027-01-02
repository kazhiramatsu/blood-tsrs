## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.722 | 1.482 | 2.336 | 8.37 | 1.43 |
| startup | npm | 2.811 | 2.454 | 5.058 | 17.44 | 4.10 |
| startup | simd128 | 2.951 | 2.451 | 3.923 | 17.19 | 4.11 |
| jsonc | native | 9.409 | 8.026 | 14.785 | 17.44 | 47.78 |
| jsonc | npm | 13.102 | 11.972 | 16.776 | 27.75 | 86.21 |
| jsonc | simd128 | 12.982 | 11.636 | 18.220 | 27.83 | 83.16 |
| tsdoc | native | 17.407 | 16.024 | 22.770 | 28.75 | 108.37 |
| tsdoc | npm | 25.381 | 23.331 | 33.427 | 30.13 | 197.54 |
| tsdoc | simd128 | 25.600 | 22.899 | 35.452 | 29.96 | 193.06 |
| date-fns | native | 45.540 | 43.623 | 53.271 | 46.02 | 298.58 |
| date-fns | npm | 66.427 | 64.503 | 75.488 | 41.22 | 549.67 |
| date-fns | simd128 | 65.045 | 63.260 | 74.894 | 41.26 | 530.44 |
| locales | native | 90.282 | 86.522 | 99.059 | 58.14 | 705.59 |
| locales | npm | 142.466 | 139.831 | 150.164 | 52.75 | 1275.81 |
| locales | simd128 | 140.416 | 136.841 | 148.578 | 52.80 | 1255.45 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.050× | 1.632× | 1.713× |
| jsonc | 0.991× | 1.392× | 1.380× |
| tsdoc | 1.009× | 1.458× | 1.471× |
| date-fns | 0.979× | 1.459× | 1.428× |
| locales | 0.986× | 1.578× | 1.555× |
| Geometric mean | 0.991× | 1.470× | 1.457× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 20/36 | 0.9873× | 0.9858× |
| jsonc | 21/36 | 0.9792× | 1.0030× |
| tsdoc | 18/36 | 0.9946× | 0.9944× |
| date-fns | 27/36 | 0.9786× | 1.0011× |
| locales | 34/36 | 0.9856× | 1.0009× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.10 | 4.11 | 1.003× |
| jsonc | 86.60 | 83.50 | 0.964× |
| tsdoc | 198.42 | 194.00 | 0.978× |
| date-fns | 551.90 | 532.65 | 0.965× |
| locales | 1281.12 | 1260.77 | 0.984× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | npm | 3.5 | 1.0 | 5.0 | 5.0 |
| jsonc | simd128 | 3.0 | 2.0 | 5.0 | 5.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 8.0 |
| tsdoc | npm | 6.0 | 2.0 | 8.0 | 13.0 |
| tsdoc | simd128 | 6.5 | 2.0 | 8.5 | 13.0 |
| date-fns | native | 16.5 | 5.0 | 22.0 | 18.0 |
| date-fns | npm | 24.0 | 7.0 | 31.0 | 28.0 |
| date-fns | simd128 | 22.0 | 7.0 | 29.0 | 27.0 |
| locales | native | 25.0 | 8.0 | 33.0 | 53.0 |
| locales | npm | 38.0 | 11.0 | 49.0 | 86.0 |
| locales | simd128 | 35.0 | 11.0 | 46.0 | 86.0 |
