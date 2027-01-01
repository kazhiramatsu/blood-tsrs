## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.493 | 2.144 | 7.771 | 8.45 | n/a |
| startup | cargo | 2.461 | 2.066 | 5.710 | 9.29 | n/a |
| startup | npm | 4.455 | 3.645 | 13.717 | 17.46 | n/a |
| jsonc | native | 11.487 | 9.829 | 14.017 | 17.44 | n/a |
| jsonc | cargo | 12.185 | 10.589 | 14.395 | 20.28 | n/a |
| jsonc | npm | 15.907 | 13.512 | 28.680 | 27.73 | n/a |
| tsdoc | native | 19.740 | 17.321 | 23.038 | 28.75 | n/a |
| tsdoc | cargo | 21.784 | 19.161 | 28.196 | 24.82 | n/a |
| tsdoc | npm | 29.391 | 25.497 | 34.795 | 30.12 | n/a |
| date-fns | native | 50.504 | 47.172 | 57.774 | 46.05 | n/a |
| date-fns | cargo | 55.711 | 53.664 | 60.025 | 40.02 | n/a |
| date-fns | npm | 74.979 | 71.873 | 82.679 | 41.02 | n/a |
| locales | native | 91.963 | 85.775 | 132.504 | 58.11 | n/a |
| locales | cargo | 104.028 | 98.418 | 159.608 | 51.66 | n/a |
| locales | npm | 147.217 | 140.641 | 208.290 | 52.57 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.810× | 0.987× | 1.787× |
| jsonc | 1.305× | 1.061× | 1.385× |
| tsdoc | 1.349× | 1.104× | 1.489× |
| date-fns | 1.346× | 1.103× | 1.485× |
| locales | 1.415× | 1.131× | 1.601× |
| Geometric mean | 1.353× | 1.099× | 1.488× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 1/36 | 1.8781× | 1.8799× |
| jsonc | 0/36 | 1.2975× | 1.3669× |
| tsdoc | 2/36 | 1.3267× | 1.2139× |
| date-fns | 0/36 | 1.3418× | 1.0250× |
| locales | 0/36 | 1.3987× | 1.0175× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 3.0 |
| jsonc | cargo | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | npm | 4.0 | 2.0 | 6.0 | 5.0 |
| tsdoc | native | 6.0 | 2.0 | 7.5 | 9.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 11.0 |
| tsdoc | npm | 8.0 | 3.0 | 11.0 | 13.0 |
| date-fns | native | 18.0 | 7.0 | 25.0 | 21.0 |
| date-fns | cargo | 20.0 | 8.0 | 28.0 | 24.0 |
| date-fns | npm | 30.0 | 10.0 | 39.0 | 28.5 |
| locales | native | 27.0 | 10.0 | 37.0 | 48.0 |
| locales | cargo | 30.0 | 11.0 | 41.0 | 59.0 |
| locales | npm | 46.0 | 14.0 | 60.0 | 79.0 |
