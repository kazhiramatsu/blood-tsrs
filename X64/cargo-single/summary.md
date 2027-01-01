## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.623 | 1.387 | 2.553 | 8.42 | 1.43 |
| startup | cargo | 1.582 | 1.363 | 2.134 | 9.30 | 1.43 |
| startup | npm | 2.842 | 2.379 | 4.297 | 17.40 | 4.10 |
| jsonc | native | 9.353 | 7.973 | 11.708 | 17.44 | 47.78 |
| jsonc | cargo | 10.158 | 8.938 | 12.572 | 20.45 | 57.87 |
| jsonc | npm | 13.103 | 11.495 | 15.785 | 27.74 | 86.20 |
| tsdoc | native | 17.436 | 15.636 | 22.397 | 21.06 | 108.42 |
| tsdoc | cargo | 19.694 | 17.914 | 26.131 | 23.38 | 131.18 |
| tsdoc | npm | 25.331 | 23.044 | 33.361 | 29.85 | 197.71 |
| date-fns | native | 40.228 | 39.111 | 53.545 | 46.08 | 298.58 |
| date-fns | cargo | 46.930 | 45.078 | 58.510 | 39.89 | 362.58 |
| date-fns | npm | 62.260 | 60.426 | 70.812 | 41.09 | 552.51 |
| locales | native | 81.161 | 79.487 | 102.805 | 58.11 | 705.59 |
| locales | cargo | 98.413 | 96.163 | 113.288 | 51.63 | 843.54 |
| locales | npm | 134.568 | 131.698 | 142.898 | 52.63 | 1280.64 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.796× | 0.974× | 1.750× |
| jsonc | 1.290× | 1.086× | 1.401× |
| tsdoc | 1.286× | 1.130× | 1.453× |
| date-fns | 1.327× | 1.167× | 1.548× |
| locales | 1.367× | 1.213× | 1.658× |
| Geometric mean | 1.317× | 1.148× | 1.512× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.7554× | 1.8709× |
| jsonc | 1/36 | 1.2965× | 1.3566× |
| tsdoc | 0/36 | 1.2775× | 1.2770× |
| date-fns | 0/36 | 1.3164× | 1.0300× |
| locales | 0/36 | 1.3609× | 1.0194× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 3.5 |
| jsonc | cargo | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | npm | 4.0 | 2.0 | 5.0 | 5.0 |
| tsdoc | native | 5.0 | 2.0 | 7.0 | 9.0 |
| tsdoc | cargo | 5.0 | 2.0 | 7.0 | 10.0 |
| tsdoc | npm | 7.0 | 2.0 | 9.0 | 13.0 |
| date-fns | native | 15.0 | 5.0 | 20.0 | 17.5 |
| date-fns | cargo | 17.0 | 6.0 | 23.0 | 22.0 |
| date-fns | npm | 24.5 | 6.0 | 31.0 | 27.0 |
| locales | native | 23.0 | 7.0 | 30.0 | 50.0 |
| locales | cargo | 27.0 | 8.0 | 35.0 | 63.0 |
| locales | npm | 37.0 | 10.0 | 47.0 | 84.0 |
