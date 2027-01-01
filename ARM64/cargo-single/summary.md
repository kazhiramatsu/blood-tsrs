## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.305 | 2.013 | 2.744 | 7.38 | 1.04 |
| startup | cargo | 2.051 | 1.888 | 2.246 | 7.64 | 1.04 |
| startup | npm | 3.592 | 3.300 | 4.080 | 15.29 | 3.99 |
| jsonc | native | 11.411 | 10.119 | 12.896 | 16.61 | 43.40 |
| jsonc | cargo | 12.263 | 11.689 | 13.017 | 18.05 | 53.05 |
| jsonc | npm | 15.783 | 14.588 | 16.497 | 25.54 | 78.44 |
| tsdoc | native | 21.400 | 20.345 | 23.330 | 19.67 | 98.63 |
| tsdoc | cargo | 24.711 | 23.639 | 25.716 | 22.42 | 119.71 |
| tsdoc | npm | 32.435 | 31.853 | 33.138 | 27.90 | 177.60 |
| date-fns | native | 55.947 | 53.029 | 57.395 | 43.39 | 275.77 |
| date-fns | cargo | 65.536 | 64.159 | 68.028 | 37.60 | 335.80 |
| date-fns | npm | 88.188 | 86.303 | 89.379 | 39.04 | 499.18 |
| locales | native | 113.999 | 112.588 | 117.759 | 55.60 | 649.75 |
| locales | cargo | 137.781 | 134.752 | 141.636 | 49.29 | 773.08 |
| locales | npm | 186.931 | 185.008 | 191.919 | 50.57 | 1152.59 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.752× | 0.890× | 1.558× |
| jsonc | 1.287× | 1.075× | 1.383× |
| tsdoc | 1.313× | 1.155× | 1.516× |
| date-fns | 1.346× | 1.171× | 1.576× |
| locales | 1.357× | 1.209× | 1.640× |
| Geometric mean | 1.325× | 1.151× | 1.526× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.7457× | 2.0005× |
| jsonc | 0/36 | 1.2713× | 1.4151× |
| tsdoc | 0/36 | 1.3124× | 1.2444× |
| date-fns | 0/36 | 1.3479× | 1.0382× |
| locales | 0/36 | 1.3589× | 1.0260× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | cargo | 4.0 | 1.0 | 5.0 | 5.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 6.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 13.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 17.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | cargo | 24.0 | 7.0 | 31.0 | 30.0 |
| date-fns | npm | 33.0 | 8.0 | 41.0 | 40.0 |
| locales | native | 31.0 | 8.0 | 39.0 | 70.0 |
| locales | cargo | 36.0 | 10.0 | 46.0 | 86.0 |
| locales | npm | 51.0 | 12.0 | 63.0 | 116.0 |
