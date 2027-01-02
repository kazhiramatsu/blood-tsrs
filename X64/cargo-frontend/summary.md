## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.605 | 2.056 | 3.283 | 8.38 | n/a |
| startup | cargo | 2.299 | 1.931 | 2.927 | 9.31 | n/a |
| startup | npm | 4.641 | 3.781 | 5.438 | 17.62 | n/a |
| jsonc | native | 8.703 | 7.455 | 11.674 | 16.04 | n/a |
| jsonc | cargo | 8.907 | 7.435 | 10.765 | 18.76 | n/a |
| jsonc | npm | 12.252 | 10.017 | 14.272 | 26.80 | n/a |
| tsdoc | native | 11.896 | 10.314 | 21.699 | 16.51 | n/a |
| tsdoc | cargo | 12.282 | 10.803 | 22.918 | 19.36 | n/a |
| tsdoc | npm | 17.624 | 15.018 | 23.941 | 28.42 | n/a |
| date-fns | native | 32.322 | 29.570 | 40.420 | 39.12 | n/a |
| date-fns | cargo | 36.659 | 34.057 | 48.141 | 36.26 | n/a |
| date-fns | npm | 50.894 | 49.022 | 60.944 | 38.04 | n/a |
| locales | native | 46.955 | 44.920 | 55.417 | 48.14 | n/a |
| locales | cargo | 52.849 | 50.280 | 61.902 | 42.09 | n/a |
| locales | npm | 77.339 | 75.078 | 86.214 | 44.62 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 2.019× | 0.882× | 1.782× |
| jsonc | 1.375× | 1.024× | 1.408× |
| tsdoc | 1.435× | 1.032× | 1.482× |
| date-fns | 1.388× | 1.134× | 1.575× |
| locales | 1.463× | 1.126× | 1.647× |
| Geometric mean | 1.415× | 1.078× | 1.525× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.9495× | 1.8920× |
| jsonc | 0/36 | 1.3679× | 1.4282× |
| tsdoc | 1/36 | 1.3649× | 1.4677× |
| date-fns | 0/36 | 1.3806× | 1.0490× |
| locales | 0/36 | 1.4631× | 1.0603× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | cargo | 4.0 | 1.0 | 6.0 | 0.0 |
| jsonc | npm | 5.0 | 2.0 | 7.0 | 0.0 |
| tsdoc | native | 7.0 | 2.0 | 9.0 | 0.0 |
| tsdoc | cargo | 8.0 | 2.0 | 10.5 | 0.0 |
| tsdoc | npm | 9.0 | 3.0 | 12.5 | 0.0 |
| date-fns | native | 22.0 | 6.0 | 28.0 | 0.0 |
| date-fns | cargo | 25.0 | 8.0 | 33.0 | 0.0 |
| date-fns | npm | 35.0 | 10.0 | 45.0 | 0.0 |
| locales | native | 31.0 | 10.0 | 40.0 | 0.0 |
| locales | cargo | 36.0 | 12.0 | 48.0 | 0.0 |
| locales | npm | 53.0 | 15.0 | 68.0 | 0.0 |
