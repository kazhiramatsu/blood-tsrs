## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.731 | 1.572 | 2.553 | 8.41 | 1.43 |
| startup | npm | 3.057 | 2.608 | 4.231 | 17.47 | 4.10 |
| startup | simd128 | 2.899 | 2.567 | 3.951 | 17.31 | 4.11 |
| jsonc | native | 6.862 | 5.791 | 8.779 | 16.03 | 27.13 |
| jsonc | npm | 9.270 | 7.746 | 12.448 | 26.25 | 48.90 |
| jsonc | simd128 | 8.640 | 7.674 | 11.298 | 26.73 | 45.83 |
| tsdoc | native | 9.082 | 7.786 | 12.167 | 16.49 | 44.23 |
| tsdoc | npm | 13.183 | 11.819 | 17.779 | 28.45 | 80.24 |
| tsdoc | simd128 | 13.685 | 11.703 | 16.545 | 28.55 | 76.00 |
| date-fns | native | 27.582 | 25.860 | 31.480 | 39.11 | 170.05 |
| date-fns | npm | 38.864 | 36.911 | 50.025 | 38.01 | 310.49 |
| date-fns | simd128 | 37.675 | 35.480 | 48.052 | 38.28 | 292.47 |
| locales | native | 39.136 | 36.614 | 53.313 | 48.14 | 254.78 |
| locales | npm | 57.378 | 56.434 | 66.113 | 44.57 | 469.36 |
| locales | simd128 | 55.226 | 53.649 | 66.943 | 44.84 | 449.14 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.948× | 1.766× | 1.675× |
| jsonc | 0.932× | 1.351× | 1.259× |
| tsdoc | 1.038× | 1.452× | 1.507× |
| date-fns | 0.969× | 1.409× | 1.366× |
| locales | 0.962× | 1.466× | 1.411× |
| Geometric mean | 0.975× | 1.419× | 1.383× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 23/36 | 0.9723× | 0.9910× |
| jsonc | 25/36 | 0.9524× | 1.0183× |
| tsdoc | 18/36 | 1.0017× | 1.0035× |
| date-fns | 28/36 | 0.9710× | 1.0072× |
| locales | 31/36 | 0.9553× | 1.0060× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.10 | 4.11 | 1.003× |
| jsonc | 49.14 | 46.05 | 0.937× |
| tsdoc | 80.83 | 76.57 | 0.947× |
| date-fns | 311.91 | 293.79 | 0.942× |
| locales | 471.80 | 451.46 | 0.957× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 4.0 | 2.0 | 5.5 | 0.0 |
| jsonc | simd128 | 3.5 | 2.0 | 5.0 | 0.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | npm | 7.0 | 2.0 | 9.0 | 0.0 |
| tsdoc | simd128 | 7.0 | 2.0 | 9.0 | 0.0 |
| date-fns | native | 18.0 | 6.0 | 24.0 | 0.0 |
| date-fns | npm | 25.0 | 8.0 | 33.0 | 0.0 |
| date-fns | simd128 | 24.0 | 8.0 | 32.0 | 0.0 |
| locales | native | 26.0 | 9.0 | 35.0 | 0.0 |
| locales | npm | 39.0 | 12.0 | 51.0 | 0.0 |
| locales | simd128 | 37.0 | 12.0 | 49.0 | 0.0 |
