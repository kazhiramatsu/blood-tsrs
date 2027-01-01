## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.414 | 2.068 | 2.929 | 7.38 | 1.04 |
| startup | npm | 3.708 | 3.379 | 4.052 | 15.16 | 3.99 |
| startup | simd128 | 3.670 | 3.313 | 4.327 | 15.41 | 4.00 |
| jsonc | native | 11.558 | 10.189 | 16.643 | 16.61 | 43.39 |
| jsonc | npm | 15.607 | 14.782 | 18.561 | 25.54 | 78.44 |
| jsonc | simd128 | 15.472 | 14.467 | 19.015 | 25.63 | 76.19 |
| tsdoc | native | 21.141 | 20.489 | 23.297 | 25.84 | 98.63 |
| tsdoc | npm | 31.785 | 31.235 | 32.677 | 27.90 | 177.60 |
| tsdoc | simd128 | 31.445 | 30.927 | 32.164 | 27.99 | 174.49 |
| date-fns | native | 54.868 | 53.722 | 57.597 | 43.39 | 275.76 |
| date-fns | npm | 86.525 | 85.265 | 87.716 | 39.04 | 499.18 |
| date-fns | simd128 | 84.710 | 83.711 | 86.083 | 39.19 | 485.83 |
| locales | native | 111.922 | 110.292 | 114.517 | 55.71 | 649.74 |
| locales | npm | 182.068 | 180.070 | 184.513 | 50.57 | 1152.59 |
| locales | simd128 | 180.021 | 178.094 | 182.429 | 50.86 | 1137.73 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.990× | 1.536× | 1.521× |
| jsonc | 0.991× | 1.350× | 1.339× |
| tsdoc | 0.989× | 1.503× | 1.487× |
| date-fns | 0.979× | 1.577× | 1.544× |
| locales | 0.989× | 1.627× | 1.608× |
| Geometric mean | 0.987× | 1.511× | 1.491× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 17/36 | 1.0027× | 1.0162× |
| jsonc | 20/36 | 0.9977× | 1.0035× |
| tsdoc | 29/36 | 0.9892× | 1.0032× |
| date-fns | 36/36 | 0.9805× | 1.0040× |
| locales | 34/36 | 0.9886× | 1.0057× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.99 | 4.00 | 1.003× |
| jsonc | 78.44 | 76.19 | 0.971× |
| tsdoc | 177.60 | 174.49 | 0.982× |
| date-fns | 499.18 | 485.83 | 0.973× |
| locales | 1152.59 | 1137.73 | 0.987× |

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
| date-fns | npm | 33.0 | 8.0 | 41.0 | 39.0 |
| date-fns | simd128 | 31.0 | 8.0 | 39.0 | 39.0 |
| locales | native | 30.0 | 8.0 | 38.0 | 69.0 |
| locales | npm | 50.0 | 12.0 | 62.0 | 112.5 |
| locales | simd128 | 48.0 | 12.0 | 60.0 | 112.0 |
