## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.702 | 1.429 | 2.479 | 8.35 | 1.43 |
| startup | cargo | 1.615 | 1.349 | 2.121 | 9.34 | 1.43 |
| startup | npm | 2.902 | 2.336 | 3.785 | 17.38 | 4.10 |
| jsonc | native | 5.756 | 5.076 | 7.668 | 16.04 | 27.13 |
| jsonc | cargo | 6.590 | 5.383 | 10.656 | 18.83 | 32.66 |
| jsonc | npm | 8.142 | 7.404 | 10.669 | 26.18 | 48.86 |
| tsdoc | native | 8.178 | 7.138 | 10.020 | 16.52 | 44.24 |
| tsdoc | cargo | 8.496 | 7.945 | 10.871 | 19.44 | 52.60 |
| tsdoc | npm | 12.044 | 10.621 | 15.678 | 28.27 | 80.34 |
| date-fns | native | 24.426 | 22.257 | 31.787 | 31.03 | 170.05 |
| date-fns | cargo | 27.025 | 24.711 | 35.874 | 36.19 | 206.40 |
| date-fns | npm | 36.918 | 34.110 | 45.275 | 37.97 | 313.14 |
| locales | native | 32.167 | 30.523 | 43.594 | 44.66 | 254.78 |
| locales | cargo | 37.458 | 35.128 | 49.085 | 41.65 | 309.71 |
| locales | npm | 54.691 | 49.682 | 62.868 | 44.43 | 473.60 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.797× | 0.949× | 1.705× |
| jsonc | 1.236× | 1.145× | 1.415× |
| tsdoc | 1.418× | 1.039× | 1.473× |
| date-fns | 1.366× | 1.106× | 1.511× |
| locales | 1.460× | 1.164× | 1.700× |
| Geometric mean | 1.367× | 1.113× | 1.521× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.8141× | 1.8597× |
| jsonc | 3/36 | 1.3326× | 1.3904× |
| tsdoc | 0/36 | 1.3793× | 1.4548× |
| date-fns | 0/36 | 1.3616× | 1.0492× |
| locales | 0/36 | 1.4317× | 1.0667× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | cargo | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | cargo | 5.0 | 2.0 | 7.0 | 0.0 |
| tsdoc | npm | 7.0 | 2.0 | 9.0 | 0.0 |
| date-fns | native | 16.0 | 5.0 | 21.0 | 0.0 |
| date-fns | cargo | 18.0 | 6.0 | 24.0 | 0.0 |
| date-fns | npm | 26.0 | 7.0 | 33.0 | 0.0 |
| locales | native | 24.0 | 7.0 | 31.0 | 0.0 |
| locales | cargo | 27.0 | 9.0 | 36.0 | 0.0 |
| locales | npm | 39.5 | 11.0 | 50.5 | 0.0 |
