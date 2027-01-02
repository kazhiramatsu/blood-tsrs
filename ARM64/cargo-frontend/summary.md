## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.339 | 1.137 | 1.433 | 7.38 | 1.04 |
| startup | cargo | 1.164 | 1.042 | 2.020 | 7.64 | 1.04 |
| startup | npm | 2.206 | 2.028 | 2.577 | 15.03 | 3.99 |
| jsonc | native | 4.576 | 4.226 | 4.823 | 15.42 | 25.03 |
| jsonc | cargo | 4.765 | 4.355 | 5.682 | 16.79 | 30.52 |
| jsonc | npm | 6.272 | 5.930 | 6.618 | 24.19 | 45.29 |
| tsdoc | native | 6.467 | 6.001 | 7.350 | 15.84 | 41.17 |
| tsdoc | cargo | 6.883 | 6.584 | 10.779 | 17.35 | 49.43 |
| tsdoc | npm | 9.133 | 8.849 | 9.661 | 25.59 | 74.05 |
| date-fns | native | 19.414 | 18.371 | 20.250 | 32.14 | 159.81 |
| date-fns | cargo | 22.350 | 21.362 | 23.305 | 33.96 | 194.66 |
| date-fns | npm | 29.667 | 29.133 | 30.945 | 35.70 | 285.97 |
| locales | native | 27.163 | 26.078 | 30.482 | 42.36 | 239.62 |
| locales | cargo | 31.588 | 30.740 | 32.883 | 39.38 | 290.42 |
| locales | npm | 44.657 | 43.548 | 46.012 | 42.12 | 431.44 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.895× | 0.870× | 1.647× |
| jsonc | 1.316× | 1.041× | 1.371× |
| tsdoc | 1.327× | 1.064× | 1.412× |
| date-fns | 1.327× | 1.151× | 1.528× |
| locales | 1.414× | 1.163× | 1.644× |
| Geometric mean | 1.345× | 1.104× | 1.485× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.8840× | 1.9668× |
| jsonc | 0/36 | 1.3227× | 1.4408× |
| tsdoc | 1/36 | 1.3275× | 1.4746× |
| date-fns | 0/36 | 1.3336× | 1.0512× |
| locales | 0/36 | 1.4108× | 1.0697× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 0.0 |
| jsonc | cargo | 2.0 | 1.0 | 3.0 | 0.0 |
| jsonc | npm | 3.0 | 1.0 | 4.0 | 0.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | cargo | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | npm | 5.0 | 1.0 | 6.0 | 0.0 |
| date-fns | native | 13.0 | 4.0 | 17.0 | 0.0 |
| date-fns | cargo | 15.5 | 4.0 | 19.5 | 0.0 |
| date-fns | npm | 21.0 | 5.0 | 26.0 | 0.0 |
| locales | native | 20.0 | 5.0 | 25.0 | 0.0 |
| locales | cargo | 23.0 | 6.0 | 29.0 | 0.0 |
| locales | npm | 32.0 | 8.0 | 40.0 | 0.0 |
