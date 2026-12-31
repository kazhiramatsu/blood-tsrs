## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.965 | 2.298 | 6.127 | 8.29 | n/a |
| startup | cargo | 2.741 | 2.151 | 3.547 | 9.18 | n/a |
| startup | npm | 5.496 | 4.569 | 7.380 | 16.53 | n/a |
| jsonc | native | 10.156 | 8.414 | 13.097 | 15.90 | n/a |
| jsonc | cargo | 10.677 | 9.012 | 13.877 | 18.66 | n/a |
| jsonc | npm | 14.617 | 12.718 | 17.612 | 26.50 | n/a |
| tsdoc | native | 14.716 | 11.548 | 19.662 | 16.38 | n/a |
| tsdoc | cargo | 16.030 | 13.195 | 19.703 | 19.31 | n/a |
| tsdoc | npm | 21.607 | 18.128 | 27.136 | 28.15 | n/a |
| date-fns | native | 40.092 | 35.930 | 49.021 | 38.98 | n/a |
| date-fns | cargo | 47.614 | 43.964 | 52.787 | 36.07 | n/a |
| date-fns | npm | 66.538 | 62.615 | 76.120 | 37.94 | n/a |
| locales | native | 56.794 | 54.078 | 67.258 | 47.99 | n/a |
| locales | cargo | 69.087 | 64.779 | 78.179 | 42.20 | n/a |
| locales | npm | 94.503 | 91.889 | 126.404 | 44.41 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 2.005× | 0.925× | 1.854× |
| jsonc | 1.369× | 1.051× | 1.439× |
| tsdoc | 1.348× | 1.089× | 1.468× |
| date-fns | 1.397× | 1.188× | 1.660× |
| locales | 1.368× | 1.216× | 1.664× |
| Geometric mean | 1.370× | 1.134× | 1.554× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 2.1079× | 1.8006× |
| jsonc | 0/36 | 1.3566× | 1.4204× |
| tsdoc | 1/36 | 1.3589× | 1.4578× |
| date-fns | 0/36 | 1.3985× | 1.0519× |
| locales | 0/36 | 1.3645× | 1.0525× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 5.0 | 2.0 | 7.0 | 0.0 |
| jsonc | cargo | 6.0 | 2.0 | 8.0 | 0.0 |
| jsonc | npm | 6.5 | 3.0 | 9.0 | 0.0 |
| tsdoc | native | 8.0 | 2.0 | 10.0 | 0.0 |
| tsdoc | cargo | 11.0 | 3.0 | 13.0 | 0.0 |
| tsdoc | npm | 12.0 | 3.0 | 15.0 | 0.0 |
| date-fns | native | 27.0 | 7.0 | 34.0 | 0.0 |
| date-fns | cargo | 33.0 | 9.0 | 42.0 | 0.0 |
| date-fns | npm | 48.5 | 10.0 | 59.0 | 0.0 |
| locales | native | 40.0 | 10.5 | 51.0 | 0.0 |
| locales | cargo | 49.0 | 14.0 | 64.0 | 0.0 |
| locales | npm | 71.0 | 15.0 | 86.0 | 0.0 |
