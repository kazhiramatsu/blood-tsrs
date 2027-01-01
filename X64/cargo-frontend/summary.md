## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.913 | 2.351 | 3.723 | 8.35 | n/a |
| startup | cargo | 2.470 | 2.014 | 3.107 | 9.30 | n/a |
| startup | npm | 4.715 | 4.040 | 5.719 | 17.44 | n/a |
| jsonc | native | 8.918 | 7.195 | 10.841 | 16.02 | n/a |
| jsonc | cargo | 8.680 | 7.585 | 10.638 | 18.75 | n/a |
| jsonc | npm | 11.789 | 10.532 | 15.062 | 26.90 | n/a |
| tsdoc | native | 11.323 | 9.768 | 13.431 | 16.51 | n/a |
| tsdoc | cargo | 11.644 | 9.657 | 14.213 | 19.35 | n/a |
| tsdoc | npm | 16.012 | 14.288 | 19.076 | 28.27 | n/a |
| date-fns | native | 31.346 | 28.315 | 37.027 | 39.12 | n/a |
| date-fns | cargo | 33.114 | 29.929 | 41.492 | 36.25 | n/a |
| date-fns | npm | 48.907 | 45.504 | 72.572 | 37.90 | n/a |
| locales | native | 42.957 | 39.785 | 52.413 | 48.15 | n/a |
| locales | cargo | 48.035 | 43.936 | 81.340 | 42.21 | n/a |
| locales | npm | 69.397 | 65.938 | 75.308 | 44.44 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.909× | 0.848× | 1.619× |
| jsonc | 1.358× | 0.973× | 1.322× |
| tsdoc | 1.375× | 1.028× | 1.414× |
| date-fns | 1.477× | 1.056× | 1.560× |
| locales | 1.445× | 1.118× | 1.615× |
| Geometric mean | 1.413× | 1.043× | 1.473× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.8513× | 1.8745× |
| jsonc | 1/36 | 1.3677× | 1.4348× |
| tsdoc | 0/36 | 1.3554× | 1.4614× |
| date-fns | 0/36 | 1.4775× | 1.0455× |
| locales | 1/36 | 1.4561× | 1.0530× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | cargo | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | npm | 4.0 | 2.0 | 6.0 | 0.0 |
| tsdoc | native | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | npm | 8.0 | 3.0 | 11.0 | 0.0 |
| date-fns | native | 19.0 | 7.0 | 26.0 | 0.0 |
| date-fns | cargo | 21.0 | 8.0 | 29.0 | 0.0 |
| date-fns | npm | 33.0 | 10.0 | 43.0 | 0.0 |
| locales | native | 28.0 | 10.0 | 37.0 | 1.0 |
| locales | cargo | 30.0 | 12.0 | 42.0 | 1.0 |
| locales | npm | 47.0 | 14.0 | 61.0 | 0.0 |
