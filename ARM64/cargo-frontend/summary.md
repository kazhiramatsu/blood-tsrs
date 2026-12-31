## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.191 | 1.884 | 2.630 | 7.38 | 1.04 |
| startup | cargo | 1.961 | 1.785 | 2.174 | 7.64 | 1.04 |
| startup | npm | 3.678 | 3.237 | 4.112 | 15.16 | 3.98 |
| jsonc | native | 7.107 | 6.368 | 8.518 | 15.29 | 24.97 |
| jsonc | cargo | 7.408 | 6.594 | 8.856 | 16.79 | 30.49 |
| jsonc | npm | 9.889 | 9.283 | 10.376 | 22.65 | 45.26 |
| tsdoc | native | 9.796 | 8.999 | 10.718 | 15.71 | 41.10 |
| tsdoc | cargo | 10.672 | 9.847 | 14.715 | 17.22 | 49.37 |
| tsdoc | npm | 14.539 | 13.749 | 15.059 | 25.53 | 74.15 |
| date-fns | native | 29.898 | 27.799 | 31.533 | 36.59 | 159.68 |
| date-fns | cargo | 33.751 | 32.399 | 35.239 | 33.89 | 194.54 |
| date-fns | npm | 46.360 | 45.546 | 47.136 | 35.63 | 288.53 |
| locales | native | 42.314 | 40.222 | 48.634 | 45.80 | 239.48 |
| locales | cargo | 48.381 | 46.495 | 51.703 | 39.38 | 290.42 |
| locales | npm | 68.716 | 67.596 | 70.896 | 42.05 | 435.41 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.875× | 0.895× | 1.679× |
| jsonc | 1.335× | 1.042× | 1.392× |
| tsdoc | 1.362× | 1.089× | 1.484× |
| date-fns | 1.374× | 1.129× | 1.551× |
| locales | 1.420× | 1.143× | 1.624× |
| Geometric mean | 1.372× | 1.100× | 1.510× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.8652× | 1.9829× |
| jsonc | 0/36 | 1.3263× | 1.3494× |
| tsdoc | 0/36 | 1.3642× | 1.4832× |
| date-fns | 0/36 | 1.3755× | 1.0512× |
| locales | 0/36 | 1.4180× | 1.0679× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | cargo | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 0.0 |
| date-fns | native | 19.0 | 5.0 | 24.0 | 0.0 |
| date-fns | cargo | 23.0 | 7.0 | 30.0 | 0.0 |
| date-fns | npm | 32.0 | 8.0 | 40.0 | 0.0 |
| locales | native | 29.0 | 8.0 | 37.0 | 0.0 |
| locales | cargo | 34.0 | 10.0 | 44.0 | 0.0 |
| locales | npm | 50.0 | 12.0 | 62.0 | 0.0 |
