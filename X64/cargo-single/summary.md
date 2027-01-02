## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.791 | 1.488 | 2.589 | 8.42 | 1.43 |
| startup | cargo | 1.752 | 1.419 | 2.529 | 9.28 | 1.43 |
| startup | npm | 2.983 | 2.466 | 4.108 | 17.41 | 4.10 |
| jsonc | native | 9.918 | 8.797 | 13.272 | 17.41 | 47.78 |
| jsonc | cargo | 10.663 | 9.784 | 14.150 | 20.19 | 57.81 |
| jsonc | npm | 14.321 | 12.406 | 18.147 | 27.70 | 86.21 |
| tsdoc | native | 18.400 | 16.691 | 23.882 | 20.76 | 108.37 |
| tsdoc | cargo | 19.999 | 19.080 | 26.206 | 23.17 | 131.11 |
| tsdoc | npm | 26.919 | 24.447 | 34.944 | 29.86 | 197.54 |
| date-fns | native | 46.024 | 43.758 | 60.234 | 46.06 | 298.58 |
| date-fns | cargo | 52.935 | 50.523 | 67.809 | 39.86 | 362.57 |
| date-fns | npm | 67.653 | 65.229 | 77.680 | 41.17 | 549.67 |
| locales | native | 92.540 | 90.162 | 105.134 | 58.10 | 705.59 |
| locales | cargo | 108.593 | 106.841 | 119.517 | 51.65 | 843.54 |
| locales | npm | 145.046 | 141.758 | 152.554 | 52.75 | 1275.81 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.703× | 0.978× | 1.666× |
| jsonc | 1.343× | 1.075× | 1.444× |
| tsdoc | 1.346× | 1.087× | 1.463× |
| date-fns | 1.278× | 1.150× | 1.470× |
| locales | 1.336× | 1.173× | 1.567× |
| Geometric mean | 1.325× | 1.121× | 1.485× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.7467× | 1.8760× |
| jsonc | 0/36 | 1.2887× | 1.3719× |
| tsdoc | 0/36 | 1.3473× | 1.2885× |
| date-fns | 1/36 | 1.2750× | 1.0330× |
| locales | 0/36 | 1.3335× | 1.0213× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | cargo | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | npm | 4.0 | 2.0 | 6.0 | 5.0 |
| tsdoc | native | 5.0 | 2.0 | 7.0 | 9.0 |
| tsdoc | cargo | 5.0 | 2.0 | 7.0 | 10.5 |
| tsdoc | npm | 7.0 | 3.0 | 10.0 | 13.0 |
| date-fns | native | 18.0 | 6.0 | 24.0 | 19.0 |
| date-fns | cargo | 20.0 | 7.0 | 27.0 | 23.0 |
| date-fns | npm | 25.0 | 8.0 | 33.0 | 29.0 |
| locales | native | 25.0 | 9.0 | 34.0 | 54.0 |
| locales | cargo | 29.0 | 10.0 | 39.0 | 66.0 |
| locales | npm | 38.0 | 12.0 | 50.0 | 87.0 |
