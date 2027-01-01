## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.692 | 2.326 | 3.391 | 8.45 | n/a |
| startup | npm | 4.369 | 3.821 | 5.190 | 17.46 | n/a |
| startup | simd128 | 4.381 | 3.883 | 5.450 | 17.40 | n/a |
| jsonc | native | 8.396 | 6.990 | 10.224 | 16.02 | n/a |
| jsonc | npm | 10.964 | 9.717 | 13.612 | 26.87 | n/a |
| jsonc | simd128 | 11.594 | 9.683 | 12.853 | 27.20 | n/a |
| tsdoc | native | 10.980 | 9.315 | 13.909 | 16.96 | n/a |
| tsdoc | npm | 15.609 | 14.059 | 19.027 | 28.24 | n/a |
| tsdoc | simd128 | 15.708 | 13.773 | 18.388 | 28.50 | n/a |
| date-fns | native | 32.375 | 29.265 | 36.658 | 40.67 | n/a |
| date-fns | npm | 48.052 | 45.250 | 66.038 | 37.92 | n/a |
| date-fns | simd128 | 46.845 | 42.424 | 74.155 | 38.11 | n/a |
| locales | native | 43.144 | 39.618 | 54.272 | 48.18 | n/a |
| locales | npm | 68.332 | 66.042 | 74.232 | 44.44 | n/a |
| locales | simd128 | 65.852 | 63.447 | 69.664 | 44.66 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.003× | 1.623× | 1.627× |
| jsonc | 1.057× | 1.306× | 1.381× |
| tsdoc | 1.006× | 1.422× | 1.431× |
| date-fns | 0.975× | 1.484× | 1.447× |
| locales | 0.964× | 1.584× | 1.526× |
| Geometric mean | 1.000× | 1.445× | 1.445× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 16/36 | 1.0061× | 0.9967× |
| jsonc | 16/36 | 1.0140× | 1.0123× |
| tsdoc | 18/36 | 1.0052× | 1.0089× |
| date-fns | 29/36 | 0.9666× | 1.0051× |
| locales | 32/36 | 0.9616× | 1.0050× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.10 | 4.11 | 1.003× |
| jsonc | 49.11 | 46.09 | 0.938× |
| tsdoc | 80.97 | 76.79 | 0.948× |
| date-fns | 314.78 | 297.20 | 0.944× |
| locales | 476.39 | 456.84 | 0.959× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | npm | 4.0 | 2.0 | 6.0 | 0.0 |
| jsonc | simd128 | 4.0 | 2.0 | 6.0 | 0.0 |
| tsdoc | native | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | npm | 7.0 | 3.0 | 10.0 | 0.0 |
| tsdoc | simd128 | 7.0 | 3.0 | 10.5 | 0.0 |
| date-fns | native | 19.0 | 7.0 | 26.0 | 0.0 |
| date-fns | npm | 31.0 | 10.0 | 41.0 | 0.0 |
| date-fns | simd128 | 30.0 | 9.5 | 39.0 | 0.0 |
| locales | native | 27.0 | 10.0 | 37.0 | 1.0 |
| locales | npm | 46.0 | 14.0 | 60.0 | 0.0 |
| locales | simd128 | 44.0 | 14.0 | 58.0 | 0.0 |
