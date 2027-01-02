## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.426 | 1.255 | 1.559 | 7.38 | 1.04 |
| startup | cargo | 1.260 | 1.167 | 1.582 | 7.64 | 1.04 |
| startup | npm | 2.280 | 2.073 | 2.520 | 15.43 | 3.99 |
| jsonc | native | 4.884 | 4.543 | 5.600 | 15.41 | 25.03 |
| jsonc | cargo | 4.993 | 4.706 | 9.238 | 16.85 | 30.54 |
| jsonc | npm | 6.560 | 6.096 | 6.950 | 23.97 | 45.24 |
| tsdoc | native | 7.058 | 6.498 | 11.877 | 15.83 | 41.16 |
| tsdoc | cargo | 7.448 | 6.878 | 8.710 | 17.35 | 49.43 |
| tsdoc | npm | 9.678 | 9.138 | 10.537 | 24.92 | 73.98 |
| date-fns | native | 20.705 | 19.806 | 22.996 | 36.60 | 159.68 |
| date-fns | cargo | 23.927 | 22.467 | 25.939 | 33.91 | 194.66 |
| date-fns | npm | 31.178 | 30.375 | 32.226 | 35.57 | 285.67 |
| locales | native | 30.393 | 27.852 | 33.828 | 42.84 | 239.48 |
| locales | cargo | 33.753 | 32.759 | 36.455 | 39.39 | 290.48 |
| locales | npm | 46.771 | 46.198 | 47.601 | 41.99 | 430.96 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.810× | 0.884× | 1.600× |
| jsonc | 1.314× | 1.022× | 1.343× |
| tsdoc | 1.299× | 1.055× | 1.371× |
| date-fns | 1.303× | 1.156× | 1.506× |
| locales | 1.386× | 1.111× | 1.539× |
| Geometric mean | 1.325× | 1.085× | 1.437× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.7864× | 2.0182× |
| jsonc | 1/36 | 1.3142× | 1.4228× |
| tsdoc | 0/36 | 1.2986× | 1.4357× |
| date-fns | 0/36 | 1.3052× | 1.0490× |
| locales | 0/36 | 1.3859× | 1.0661× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 0.0 |
| jsonc | cargo | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 3.0 | 1.0 | 4.0 | 0.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | cargo | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | npm | 5.0 | 1.0 | 6.0 | 0.0 |
| date-fns | native | 14.0 | 4.0 | 18.0 | 0.0 |
| date-fns | cargo | 17.0 | 4.0 | 21.0 | 0.0 |
| date-fns | npm | 21.0 | 5.0 | 26.0 | 0.0 |
| locales | native | 21.0 | 5.0 | 26.0 | 0.0 |
| locales | cargo | 24.0 | 6.0 | 30.0 | 0.0 |
| locales | npm | 33.0 | 8.0 | 41.0 | 0.0 |
