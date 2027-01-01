## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.788 | 1.572 | 2.661 | 8.43 | 1.43 |
| startup | npm | 3.082 | 2.550 | 4.762 | 17.45 | 4.10 |
| startup | simd128 | 2.972 | 2.550 | 4.213 | 17.70 | 4.11 |
| jsonc | native | 6.326 | 5.602 | 8.534 | 16.03 | 27.13 |
| jsonc | npm | 8.399 | 7.729 | 11.156 | 26.16 | 48.86 |
| jsonc | simd128 | 8.730 | 7.794 | 10.567 | 26.68 | 45.90 |
| tsdoc | native | 9.032 | 8.119 | 11.844 | 16.49 | 44.23 |
| tsdoc | npm | 12.639 | 11.654 | 16.203 | 28.23 | 80.34 |
| tsdoc | simd128 | 12.814 | 11.378 | 17.180 | 28.62 | 76.29 |
| date-fns | native | 27.254 | 25.392 | 28.426 | 39.11 | 170.05 |
| date-fns | npm | 39.057 | 37.351 | 48.449 | 37.82 | 313.14 |
| date-fns | simd128 | 37.790 | 36.092 | 47.925 | 38.13 | 296.02 |
| locales | native | 36.738 | 35.744 | 49.669 | 47.14 | 254.78 |
| locales | npm | 56.421 | 54.279 | 67.470 | 44.36 | 473.60 |
| locales | simd128 | 54.863 | 52.791 | 63.726 | 44.72 | 454.97 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.964× | 1.723× | 1.662× |
| jsonc | 1.039× | 1.328× | 1.380× |
| tsdoc | 1.014× | 1.399× | 1.419× |
| date-fns | 0.968× | 1.433× | 1.387× |
| locales | 0.972× | 1.536× | 1.493× |
| Geometric mean | 0.998× | 1.422× | 1.419× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 13/36 | 1.0297× | 1.0141× |
| jsonc | 16/36 | 1.0058× | 1.0200× |
| tsdoc | 21/36 | 0.9844× | 1.0139× |
| date-fns | 30/36 | 0.9738× | 1.0081× |
| locales | 30/36 | 0.9679× | 1.0079× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.09 | 4.11 | 1.003× |
| jsonc | 49.09 | 46.13 | 0.940× |
| tsdoc | 80.94 | 76.88 | 0.950× |
| date-fns | 314.65 | 297.51 | 0.946× |
| locales | 476.18 | 457.54 | 0.961× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | simd128 | 3.0 | 1.5 | 5.0 | 0.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | npm | 7.0 | 2.0 | 9.0 | 0.0 |
| tsdoc | simd128 | 6.0 | 2.0 | 8.5 | 0.0 |
| date-fns | native | 17.0 | 6.0 | 23.0 | 0.0 |
| date-fns | npm | 25.0 | 8.0 | 33.0 | 0.0 |
| date-fns | simd128 | 24.0 | 8.0 | 32.0 | 0.0 |
| locales | native | 25.0 | 9.0 | 34.0 | 0.0 |
| locales | npm | 39.0 | 12.0 | 51.0 | 0.0 |
| locales | simd128 | 37.0 | 12.0 | 49.0 | 0.0 |
