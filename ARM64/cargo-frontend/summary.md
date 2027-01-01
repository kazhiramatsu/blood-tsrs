## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.087 | 1.821 | 2.492 | 7.38 | 1.04 |
| startup | cargo | 1.874 | 1.658 | 1.994 | 7.64 | 1.04 |
| startup | npm | 3.387 | 3.057 | 3.540 | 15.16 | 3.99 |
| jsonc | native | 6.827 | 6.320 | 10.045 | 15.29 | 24.97 |
| jsonc | cargo | 7.083 | 6.667 | 7.716 | 16.79 | 30.49 |
| jsonc | npm | 9.239 | 8.866 | 9.860 | 22.33 | 45.34 |
| tsdoc | native | 9.523 | 8.703 | 10.290 | 15.71 | 41.10 |
| tsdoc | cargo | 10.231 | 9.603 | 10.957 | 17.22 | 49.37 |
| tsdoc | npm | 13.714 | 12.891 | 14.402 | 25.47 | 74.25 |
| date-fns | native | 29.345 | 27.004 | 30.771 | 36.60 | 159.68 |
| date-fns | cargo | 33.231 | 31.515 | 34.632 | 33.90 | 194.54 |
| date-fns | npm | 45.105 | 44.381 | 46.836 | 35.70 | 288.96 |
| locales | native | 41.664 | 39.259 | 44.901 | 45.80 | 239.48 |
| locales | cargo | 47.798 | 45.984 | 49.638 | 39.38 | 290.41 |
| locales | npm | 67.636 | 66.846 | 69.752 | 42.12 | 435.99 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.808× | 0.898× | 1.623× |
| jsonc | 1.304× | 1.038× | 1.353× |
| tsdoc | 1.340× | 1.074× | 1.440× |
| date-fns | 1.357× | 1.132× | 1.537× |
| locales | 1.415× | 1.147× | 1.623× |
| Geometric mean | 1.354× | 1.097× | 1.485× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.7878× | 1.9834× |
| jsonc | 0/36 | 1.3111× | 1.3298× |
| tsdoc | 0/36 | 1.3415× | 1.4793× |
| date-fns | 0/36 | 1.3552× | 1.0530× |
| locales | 0/36 | 1.4137× | 1.0696× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | cargo | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | npm | 7.0 | 2.0 | 9.0 | 0.0 |
| date-fns | native | 20.0 | 5.0 | 25.0 | 0.0 |
| date-fns | cargo | 23.0 | 7.0 | 30.0 | 0.0 |
| date-fns | npm | 31.5 | 8.0 | 39.5 | 0.0 |
| locales | native | 29.0 | 7.0 | 36.0 | 0.0 |
| locales | cargo | 33.5 | 10.0 | 43.5 | 0.0 |
| locales | npm | 49.0 | 12.0 | 61.0 | 0.0 |
