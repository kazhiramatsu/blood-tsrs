## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 3.006 | 2.351 | 3.519 | 8.29 | n/a |
| startup | cargo | 2.656 | 2.142 | 4.001 | 9.18 | n/a |
| startup | npm | 5.778 | 4.583 | 6.393 | 16.52 | n/a |
| jsonc | native | 15.339 | 12.514 | 18.463 | 17.28 | n/a |
| jsonc | cargo | 17.978 | 15.094 | 22.390 | 20.09 | n/a |
| jsonc | npm | 23.393 | 19.268 | 28.092 | 27.60 | n/a |
| tsdoc | native | 26.985 | 25.527 | 35.828 | 28.55 | n/a |
| tsdoc | cargo | 35.976 | 32.371 | 46.342 | 24.69 | n/a |
| tsdoc | npm | 43.279 | 39.460 | 56.868 | 30.18 | n/a |
| date-fns | native | 68.028 | 65.944 | 73.515 | 46.27 | n/a |
| date-fns | cargo | 89.642 | 84.474 | 100.118 | 40.04 | n/a |
| date-fns | npm | 110.303 | 108.954 | 121.997 | 41.06 | n/a |
| locales | native | 132.635 | 130.243 | 140.475 | 58.14 | n/a |
| locales | cargo | 177.634 | 174.059 | 186.664 | 51.66 | n/a |
| locales | npm | 228.520 | 225.381 | 236.348 | 52.60 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 2.176× | 0.884× | 1.922× |
| jsonc | 1.301× | 1.172× | 1.525× |
| tsdoc | 1.203× | 1.333× | 1.604× |
| date-fns | 1.230× | 1.318× | 1.621× |
| locales | 1.286× | 1.339× | 1.723× |
| Geometric mean | 1.255× | 1.289× | 1.617× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 2.1609× | 1.7994× |
| jsonc | 0/36 | 1.2821× | 1.3739× |
| tsdoc | 4/36 | 1.2011× | 1.2225× |
| date-fns | 0/36 | 1.2343× | 1.0255× |
| locales | 0/36 | 1.2865× | 1.0182× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 5.0 | 2.0 | 7.0 | 5.0 |
| jsonc | cargo | 6.0 | 2.0 | 8.0 | 7.0 |
| jsonc | npm | 6.0 | 2.0 | 8.0 | 7.5 |
| tsdoc | native | 8.0 | 2.0 | 10.0 | 13.0 |
| tsdoc | cargo | 10.0 | 2.0 | 12.0 | 19.0 |
| tsdoc | npm | 13.0 | 3.0 | 16.0 | 21.5 |
| date-fns | native | 26.0 | 8.0 | 34.5 | 29.0 |
| date-fns | cargo | 33.0 | 9.0 | 42.0 | 44.0 |
| date-fns | npm | 45.0 | 10.0 | 55.0 | 47.0 |
| locales | native | 39.5 | 11.0 | 50.0 | 76.0 |
| locales | cargo | 49.0 | 15.0 | 65.0 | 109.0 |
| locales | npm | 70.0 | 15.0 | 85.0 | 134.0 |
