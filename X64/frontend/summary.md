## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.132 | 1.842 | 2.995 | 8.35 | n/a |
| startup | npm | 3.694 | 3.180 | 5.035 | 17.06 | n/a |
| startup | simd128 | 3.982 | 3.199 | 5.554 | 17.17 | n/a |
| jsonc | native | 8.079 | 6.979 | 12.954 | 16.01 | n/a |
| jsonc | npm | 11.024 | 9.641 | 14.452 | 26.19 | n/a |
| jsonc | simd128 | 10.715 | 9.273 | 15.279 | 27.11 | n/a |
| tsdoc | native | 11.377 | 9.854 | 15.987 | 16.51 | n/a |
| tsdoc | npm | 15.748 | 14.653 | 22.731 | 28.26 | n/a |
| tsdoc | simd128 | 16.078 | 14.448 | 22.150 | 28.58 | n/a |
| date-fns | native | 34.071 | 32.046 | 44.069 | 39.11 | n/a |
| date-fns | npm | 49.026 | 46.892 | 60.411 | 37.93 | n/a |
| date-fns | simd128 | 47.866 | 44.925 | 57.557 | 38.25 | n/a |
| locales | native | 47.201 | 45.710 | 57.786 | 48.15 | n/a |
| locales | npm | 71.193 | 68.057 | 83.620 | 44.47 | n/a |
| locales | simd128 | 68.958 | 66.165 | 82.113 | 44.80 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.078× | 1.733× | 1.868× |
| jsonc | 0.972× | 1.365× | 1.326× |
| tsdoc | 1.021× | 1.384× | 1.413× |
| date-fns | 0.976× | 1.439× | 1.405× |
| locales | 0.969× | 1.508× | 1.461× |
| Geometric mean | 0.984× | 1.423× | 1.400× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 15/36 | 1.0389× | 1.0068× |
| jsonc | 21/36 | 0.9738× | 1.0351× |
| tsdoc | 20/36 | 0.9829× | 1.0115× |
| date-fns | 24/36 | 0.9565× | 1.0083× |
| locales | 28/36 | 0.9669× | 1.0073× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.10 | 4.11 | 1.003× |
| jsonc | 49.12 | 46.19 | 0.940× |
| tsdoc | 80.98 | 76.94 | 0.950× |
| date-fns | 314.82 | 297.78 | 0.946× |
| locales | 476.50 | 457.62 | 0.960× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 6.0 | 0.0 |
| jsonc | npm | 4.5 | 2.0 | 7.0 | 0.0 |
| jsonc | simd128 | 5.0 | 2.0 | 7.0 | 0.0 |
| tsdoc | native | 7.0 | 2.0 | 9.0 | 0.0 |
| tsdoc | npm | 9.0 | 3.0 | 12.0 | 0.0 |
| tsdoc | simd128 | 8.0 | 3.0 | 11.0 | 0.0 |
| date-fns | native | 23.0 | 7.0 | 30.0 | 0.0 |
| date-fns | npm | 34.0 | 9.0 | 43.0 | 0.0 |
| date-fns | simd128 | 32.0 | 9.0 | 41.0 | 0.0 |
| locales | native | 33.0 | 9.0 | 43.0 | 0.0 |
| locales | npm | 51.0 | 14.0 | 64.0 | 0.0 |
| locales | simd128 | 49.0 | 13.0 | 62.5 | 0.0 |
