## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.374 | 2.051 | 2.655 | 7.38 | 1.04 |
| startup | cargo | 2.104 | 1.851 | 5.016 | 7.64 | 1.04 |
| startup | npm | 3.754 | 3.532 | 3.984 | 15.16 | 3.99 |
| jsonc | native | 7.616 | 6.571 | 8.977 | 15.29 | 24.97 |
| jsonc | cargo | 7.610 | 7.188 | 8.189 | 16.79 | 30.49 |
| jsonc | npm | 10.009 | 9.555 | 10.297 | 22.59 | 45.33 |
| tsdoc | native | 10.338 | 9.418 | 16.453 | 15.71 | 41.10 |
| tsdoc | cargo | 11.126 | 10.355 | 12.013 | 17.22 | 49.37 |
| tsdoc | npm | 14.737 | 14.109 | 15.709 | 25.54 | 74.24 |
| date-fns | native | 31.110 | 28.409 | 32.842 | 36.60 | 159.68 |
| date-fns | cargo | 35.193 | 32.538 | 38.559 | 33.90 | 194.53 |
| date-fns | npm | 47.110 | 46.753 | 48.375 | 35.63 | 288.90 |
| locales | native | 44.470 | 42.771 | 46.134 | 45.80 | 239.48 |
| locales | cargo | 50.303 | 48.754 | 51.469 | 39.42 | 290.41 |
| locales | npm | 70.111 | 69.398 | 71.033 | 42.05 | 435.88 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.784× | 0.886× | 1.581× |
| jsonc | 1.315× | 0.999× | 1.314× |
| tsdoc | 1.325× | 1.076× | 1.426× |
| date-fns | 1.339× | 1.131× | 1.514× |
| locales | 1.394× | 1.131× | 1.577× |
| Geometric mean | 1.343× | 1.083× | 1.454× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 1/36 | 1.7661× | 1.9834× |
| jsonc | 0/36 | 1.3059× | 1.3455× |
| tsdoc | 0/36 | 1.3308× | 1.4835× |
| date-fns | 0/36 | 1.3432× | 1.0510× |
| locales | 0/36 | 1.3942× | 1.0668× |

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
| locales | native | 31.0 | 8.0 | 39.0 | 1.0 |
| locales | cargo | 35.0 | 10.0 | 45.0 | 1.0 |
| locales | npm | 51.0 | 12.0 | 63.0 | 0.0 |
