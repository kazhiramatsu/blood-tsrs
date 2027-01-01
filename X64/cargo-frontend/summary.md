## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.713 | 1.516 | 3.236 | 8.36 | 1.43 |
| startup | cargo | 1.658 | 1.466 | 3.106 | 9.30 | 1.43 |
| startup | npm | 2.999 | 2.661 | 3.626 | 17.43 | 4.10 |
| jsonc | native | 6.389 | 5.622 | 11.968 | 16.02 | 27.13 |
| jsonc | cargo | 6.764 | 5.914 | 8.770 | 18.74 | 32.66 |
| jsonc | npm | 9.762 | 7.980 | 12.232 | 26.71 | 48.86 |
| tsdoc | native | 9.206 | 8.411 | 11.521 | 16.50 | 44.23 |
| tsdoc | cargo | 9.707 | 8.633 | 12.811 | 19.33 | 52.60 |
| tsdoc | npm | 14.151 | 11.969 | 17.670 | 28.20 | 80.34 |
| date-fns | native | 27.219 | 25.075 | 35.479 | 39.11 | 170.05 |
| date-fns | cargo | 29.407 | 27.982 | 38.366 | 36.17 | 206.39 |
| date-fns | npm | 39.934 | 38.170 | 50.102 | 37.85 | 313.14 |
| locales | native | 37.508 | 35.679 | 48.383 | 45.02 | 254.78 |
| locales | cargo | 42.228 | 40.303 | 53.028 | 41.70 | 309.71 |
| locales | npm | 57.311 | 55.236 | 68.343 | 44.40 | 473.60 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.809× | 0.968× | 1.751× |
| jsonc | 1.443× | 1.059× | 1.528× |
| tsdoc | 1.458× | 1.054× | 1.537× |
| date-fns | 1.358× | 1.080× | 1.467× |
| locales | 1.357× | 1.126× | 1.528× |
| Geometric mean | 1.403× | 1.079× | 1.515× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 1/36 | 1.8209× | 1.8749× |
| jsonc | 0/36 | 1.3780× | 1.4255× |
| tsdoc | 0/36 | 1.4249× | 1.4589× |
| date-fns | 0/36 | 1.3560× | 1.0467× |
| locales | 0/36 | 1.3502× | 1.0648× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | cargo | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 4.0 | 2.0 | 5.0 | 0.0 |
| tsdoc | native | 5.0 | 1.5 | 6.0 | 0.0 |
| tsdoc | cargo | 5.0 | 2.0 | 7.0 | 0.0 |
| tsdoc | npm | 7.0 | 2.0 | 9.0 | 0.0 |
| date-fns | native | 18.0 | 6.0 | 23.0 | 0.0 |
| date-fns | cargo | 19.0 | 7.0 | 26.0 | 0.0 |
| date-fns | npm | 27.0 | 8.0 | 35.0 | 0.0 |
| locales | native | 25.0 | 8.0 | 33.5 | 0.0 |
| locales | cargo | 29.0 | 10.0 | 39.0 | 0.0 |
| locales | npm | 41.0 | 12.0 | 53.0 | 0.0 |
