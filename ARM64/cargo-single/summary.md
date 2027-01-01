## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.138 | 1.824 | 2.299 | 7.38 | 1.04 |
| startup | cargo | 1.913 | 1.688 | 2.075 | 7.64 | 1.04 |
| startup | npm | 3.460 | 3.096 | 3.761 | 15.16 | 3.99 |
| jsonc | native | 10.577 | 9.534 | 11.274 | 16.61 | 43.40 |
| jsonc | cargo | 11.593 | 11.066 | 12.161 | 18.05 | 53.05 |
| jsonc | npm | 14.843 | 14.314 | 15.536 | 25.34 | 78.46 |
| tsdoc | native | 19.941 | 18.624 | 21.553 | 19.61 | 98.63 |
| tsdoc | cargo | 23.666 | 22.284 | 24.225 | 22.47 | 119.71 |
| tsdoc | npm | 30.621 | 29.695 | 31.229 | 27.31 | 177.64 |
| date-fns | native | 53.030 | 50.084 | 54.980 | 43.38 | 275.76 |
| date-fns | cargo | 62.014 | 61.108 | 68.083 | 37.60 | 335.80 |
| date-fns | npm | 83.797 | 82.604 | 85.350 | 39.10 | 499.29 |
| locales | native | 108.277 | 107.257 | 113.706 | 55.59 | 649.75 |
| locales | cargo | 130.234 | 129.014 | 132.431 | 49.29 | 773.08 |
| locales | npm | 178.145 | 177.016 | 179.858 | 50.64 | 1152.73 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.809× | 0.895× | 1.618× |
| jsonc | 1.280× | 1.096× | 1.403× |
| tsdoc | 1.294× | 1.187× | 1.536× |
| date-fns | 1.351× | 1.169× | 1.580× |
| locales | 1.368× | 1.203× | 1.645× |
| Geometric mean | 1.323× | 1.163× | 1.539× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.8067× | 1.9834× |
| jsonc | 0/36 | 1.2808× | 1.4042× |
| tsdoc | 0/36 | 1.2988× | 1.2154× |
| date-fns | 0/36 | 1.3551× | 1.0401× |
| locales | 0/36 | 1.3684× | 1.0273× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | cargo | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 5.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 10.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 13.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 16.0 |
| date-fns | native | 20.0 | 5.0 | 25.0 | 23.0 |
| date-fns | cargo | 23.0 | 7.0 | 30.0 | 28.0 |
| date-fns | npm | 32.0 | 8.0 | 40.0 | 38.0 |
| locales | native | 29.0 | 7.0 | 36.0 | 66.0 |
| locales | cargo | 34.0 | 10.0 | 44.0 | 82.0 |
| locales | npm | 49.0 | 12.0 | 61.0 | 109.0 |
