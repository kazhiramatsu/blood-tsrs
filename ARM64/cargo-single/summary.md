## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.327 | 1.136 | 1.670 | 7.38 | 1.04 |
| startup | cargo | 1.172 | 1.070 | 1.452 | 7.64 | 1.04 |
| startup | npm | 2.186 | 2.034 | 2.609 | 15.03 | 3.99 |
| jsonc | native | 7.156 | 6.608 | 7.936 | 16.87 | 43.45 |
| jsonc | cargo | 7.816 | 7.581 | 8.097 | 18.29 | 53.09 |
| jsonc | npm | 9.987 | 9.712 | 10.486 | 25.70 | 78.41 |
| tsdoc | native | 13.274 | 12.658 | 17.540 | 19.74 | 98.69 |
| tsdoc | cargo | 15.687 | 15.274 | 16.353 | 21.18 | 119.77 |
| tsdoc | npm | 20.043 | 19.537 | 20.490 | 27.44 | 177.46 |
| date-fns | native | 34.422 | 33.885 | 34.917 | 43.52 | 275.88 |
| date-fns | cargo | 40.623 | 39.564 | 41.744 | 37.57 | 335.83 |
| date-fns | npm | 53.007 | 52.424 | 53.564 | 39.24 | 496.32 |
| locales | native | 65.689 | 65.266 | 66.496 | 55.60 | 649.75 |
| locales | cargo | 81.278 | 80.740 | 82.269 | 49.30 | 773.20 |
| locales | npm | 109.794 | 108.968 | 110.564 | 50.71 | 1148.21 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.864× | 0.884× | 1.648× |
| jsonc | 1.278× | 1.092× | 1.396× |
| tsdoc | 1.278× | 1.182× | 1.510× |
| date-fns | 1.305× | 1.180× | 1.540× |
| locales | 1.351× | 1.237× | 1.671× |
| Geometric mean | 1.302× | 1.172× | 1.526× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.8477× | 1.9668× |
| jsonc | 0/36 | 1.2699× | 1.4047× |
| tsdoc | 0/36 | 1.2858× | 1.2957× |
| date-fns | 0/36 | 1.3019× | 1.0443× |
| locales | 0/36 | 1.3487× | 1.0287× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 2.0 |
| jsonc | cargo | 2.0 | 1.0 | 3.0 | 3.0 |
| jsonc | npm | 3.0 | 1.0 | 4.0 | 4.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | cargo | 4.0 | 1.0 | 5.0 | 9.0 |
| tsdoc | npm | 5.0 | 1.0 | 6.0 | 11.0 |
| date-fns | native | 14.0 | 4.0 | 18.0 | 14.0 |
| date-fns | cargo | 16.0 | 4.0 | 20.0 | 18.0 |
| date-fns | npm | 21.0 | 5.0 | 26.0 | 23.0 |
| locales | native | 20.0 | 5.0 | 25.0 | 37.0 |
| locales | cargo | 23.0 | 6.0 | 29.0 | 49.0 |
| locales | npm | 32.0 | 8.0 | 40.0 | 64.0 |
