## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.320 | 2.026 | 3.169 | 7.38 | 1.04 |
| startup | cargo | 2.057 | 1.849 | 2.323 | 7.64 | 1.04 |
| startup | npm | 3.595 | 3.305 | 3.997 | 15.29 | 3.99 |
| jsonc | native | 7.278 | 6.348 | 8.524 | 15.29 | 24.97 |
| jsonc | cargo | 7.459 | 7.061 | 8.078 | 16.79 | 30.49 |
| jsonc | npm | 9.728 | 9.060 | 10.349 | 22.45 | 45.33 |
| tsdoc | native | 10.267 | 9.189 | 11.949 | 15.71 | 41.10 |
| tsdoc | cargo | 10.711 | 10.229 | 11.557 | 17.22 | 49.37 |
| tsdoc | npm | 14.386 | 13.796 | 15.444 | 25.54 | 74.24 |
| date-fns | native | 30.878 | 28.455 | 31.982 | 36.61 | 159.68 |
| date-fns | cargo | 34.566 | 32.291 | 37.745 | 33.89 | 194.53 |
| date-fns | npm | 46.692 | 45.645 | 47.972 | 35.68 | 288.90 |
| locales | native | 43.751 | 42.735 | 45.552 | 45.81 | 239.48 |
| locales | cargo | 50.515 | 48.882 | 55.517 | 39.44 | 290.41 |
| locales | npm | 70.085 | 68.401 | 71.257 | 42.08 | 435.88 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.747× | 0.887× | 1.549× |
| jsonc | 1.304× | 1.025× | 1.337× |
| tsdoc | 1.343× | 1.043× | 1.401× |
| date-fns | 1.351× | 1.119× | 1.512× |
| locales | 1.387× | 1.155× | 1.602× |
| Geometric mean | 1.346× | 1.084× | 1.459× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.7393× | 2.0005× |
| jsonc | 0/36 | 1.3084× | 1.3370× |
| tsdoc | 0/36 | 1.3398× | 1.4833× |
| date-fns | 0/36 | 1.3506× | 1.0527× |
| locales | 0/36 | 1.3890× | 1.0668× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | cargo | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 0.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 0.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 0.0 |
| date-fns | cargo | 24.0 | 7.0 | 31.0 | 0.0 |
| date-fns | npm | 33.0 | 8.0 | 41.0 | 0.0 |
| locales | native | 31.0 | 8.0 | 39.0 | 0.0 |
| locales | cargo | 35.0 | 10.0 | 45.0 | 0.0 |
| locales | npm | 51.0 | 12.0 | 63.0 | 0.0 |
