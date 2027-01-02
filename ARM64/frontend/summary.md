## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.448 | 1.357 | 2.315 | 7.38 | 1.04 |
| startup | npm | 2.193 | 2.101 | 2.474 | 15.43 | 3.99 |
| startup | simd128 | 2.220 | 2.052 | 2.492 | 15.08 | 4.00 |
| jsonc | native | 5.099 | 4.621 | 5.762 | 15.29 | 24.97 |
| jsonc | npm | 6.566 | 6.107 | 7.085 | 22.27 | 45.24 |
| jsonc | simd128 | 6.413 | 6.082 | 6.956 | 22.29 | 43.21 |
| tsdoc | native | 7.082 | 6.310 | 8.161 | 15.72 | 41.10 |
| tsdoc | npm | 9.545 | 9.168 | 10.103 | 25.54 | 73.98 |
| tsdoc | simd128 | 9.366 | 8.930 | 10.018 | 25.89 | 71.13 |
| date-fns | native | 21.817 | 20.062 | 23.254 | 36.60 | 159.68 |
| date-fns | npm | 31.339 | 30.748 | 32.032 | 35.57 | 285.67 |
| date-fns | simd128 | 30.413 | 29.603 | 31.050 | 35.79 | 274.03 |
| locales | native | 30.155 | 27.798 | 31.490 | 45.80 | 239.48 |
| locales | npm | 46.848 | 46.008 | 47.630 | 41.99 | 430.96 |
| locales | simd128 | 45.325 | 44.634 | 45.924 | 42.21 | 417.27 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.012× | 1.515× | 1.533× |
| jsonc | 0.977× | 1.288× | 1.258× |
| tsdoc | 0.981× | 1.348× | 1.322× |
| date-fns | 0.970× | 1.436× | 1.394× |
| locales | 0.967× | 1.554× | 1.503× |
| Geometric mean | 0.974× | 1.403× | 1.366× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 16/36 | 1.0066× | 0.9774× |
| jsonc | 29/36 | 0.9779× | 1.0009× |
| tsdoc | 28/36 | 0.9813× | 1.0136× |
| date-fns | 36/36 | 0.9690× | 1.0061× |
| locales | 36/36 | 0.9692× | 1.0052× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.99 | 4.00 | 1.002× |
| jsonc | 45.24 | 43.21 | 0.955× |
| tsdoc | 73.98 | 71.13 | 0.962× |
| date-fns | 285.67 | 274.03 | 0.959× |
| locales | 430.96 | 417.27 | 0.968× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 0.0 |
| jsonc | npm | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | simd128 | 3.0 | 1.0 | 4.0 | 0.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | npm | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | simd128 | 5.0 | 1.0 | 6.0 | 0.0 |
| date-fns | native | 15.0 | 4.0 | 19.0 | 0.0 |
| date-fns | npm | 21.0 | 5.0 | 26.0 | 0.0 |
| date-fns | simd128 | 20.0 | 5.0 | 25.0 | 0.0 |
| locales | native | 21.0 | 5.0 | 26.0 | 0.0 |
| locales | npm | 33.0 | 8.0 | 41.0 | 0.0 |
| locales | simd128 | 32.0 | 8.0 | 40.0 | 0.0 |
