## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.302 | 2.068 | 3.751 | 7.38 | 1.04 |
| startup | npm | 3.803 | 3.418 | 4.143 | 15.16 | 3.98 |
| startup | simd128 | 3.818 | 3.350 | 4.532 | 15.34 | 4.00 |
| jsonc | native | 11.113 | 10.124 | 12.343 | 16.61 | 43.40 |
| jsonc | npm | 15.651 | 14.783 | 16.658 | 25.67 | 78.36 |
| jsonc | simd128 | 15.939 | 14.918 | 16.604 | 25.80 | 76.40 |
| tsdoc | native | 21.428 | 20.231 | 23.232 | 25.84 | 98.63 |
| tsdoc | npm | 32.064 | 31.492 | 33.075 | 28.02 | 177.50 |
| tsdoc | simd128 | 32.196 | 31.346 | 33.170 | 28.16 | 174.59 |
| date-fns | native | 54.220 | 51.352 | 55.518 | 43.39 | 275.76 |
| date-fns | npm | 86.497 | 85.228 | 87.873 | 39.17 | 498.87 |
| date-fns | simd128 | 85.392 | 84.441 | 86.494 | 39.36 | 486.31 |
| locales | native | 110.502 | 109.277 | 112.582 | 55.71 | 649.75 |
| locales | npm | 182.320 | 180.982 | 183.528 | 50.57 | 1151.97 |
| locales | simd128 | 181.613 | 180.383 | 183.418 | 50.83 | 1137.86 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.004× | 1.652× | 1.659× |
| jsonc | 1.018× | 1.408× | 1.434× |
| tsdoc | 1.004× | 1.496× | 1.503× |
| date-fns | 0.987× | 1.595× | 1.575× |
| locales | 0.996× | 1.650× | 1.644× |
| Geometric mean | 1.001× | 1.535× | 1.537× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 19/36 | 0.9974× | 1.0124× |
| jsonc | 15/36 | 1.0112× | 1.0051× |
| tsdoc | 14/36 | 1.0037× | 1.0047× |
| date-fns | 34/36 | 0.9887× | 1.0050× |
| locales | 29/36 | 0.9958× | 1.0052× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.98 | 4.00 | 1.003× |
| jsonc | 78.36 | 76.40 | 0.975× |
| tsdoc | 177.50 | 174.59 | 0.984× |
| date-fns | 498.87 | 486.31 | 0.975× |
| locales | 1151.97 | 1137.86 | 0.988× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 6.0 |
| jsonc | simd128 | 4.0 | 1.0 | 5.0 | 6.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 17.0 |
| tsdoc | simd128 | 7.0 | 2.0 | 9.0 | 17.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | npm | 32.0 | 8.0 | 40.0 | 39.0 |
| date-fns | simd128 | 31.0 | 8.0 | 39.0 | 39.0 |
| locales | native | 30.0 | 8.0 | 38.0 | 68.0 |
| locales | npm | 50.0 | 12.0 | 62.0 | 112.0 |
| locales | simd128 | 48.0 | 12.0 | 60.0 | 113.0 |
