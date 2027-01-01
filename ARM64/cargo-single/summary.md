## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.416 | 2.039 | 2.592 | 7.38 | 1.04 |
| startup | cargo | 2.156 | 1.944 | 2.281 | 7.64 | 1.04 |
| startup | npm | 3.841 | 3.663 | 4.111 | 15.09 | 3.99 |
| jsonc | native | 11.699 | 10.410 | 15.897 | 16.61 | 43.39 |
| jsonc | cargo | 12.497 | 11.703 | 13.568 | 18.05 | 53.04 |
| jsonc | npm | 15.799 | 15.162 | 16.377 | 25.54 | 78.44 |
| tsdoc | native | 21.584 | 19.833 | 23.844 | 19.61 | 98.63 |
| tsdoc | cargo | 24.888 | 24.052 | 26.761 | 22.45 | 119.71 |
| tsdoc | npm | 32.228 | 31.628 | 33.279 | 27.89 | 177.60 |
| date-fns | native | 55.807 | 53.904 | 60.549 | 43.40 | 275.76 |
| date-fns | cargo | 66.026 | 65.319 | 68.378 | 37.60 | 335.80 |
| date-fns | npm | 86.467 | 85.362 | 87.800 | 39.04 | 499.18 |
| locales | native | 112.463 | 110.992 | 114.659 | 55.60 | 649.75 |
| locales | cargo | 135.414 | 133.338 | 137.340 | 49.30 | 773.08 |
| locales | npm | 182.004 | 180.186 | 184.325 | 50.57 | 1152.59 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.782× | 0.892× | 1.590× |
| jsonc | 1.264× | 1.068× | 1.350× |
| tsdoc | 1.295× | 1.153× | 1.493× |
| date-fns | 1.310× | 1.183× | 1.549× |
| locales | 1.344× | 1.204× | 1.618× |
| Geometric mean | 1.303× | 1.151× | 1.500× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.7888× | 1.9748× |
| jsonc | 0/36 | 1.2642× | 1.4151× |
| tsdoc | 0/36 | 1.2988× | 1.2419× |
| date-fns | 0/36 | 1.3071× | 1.0382× |
| locales | 0/36 | 1.3447× | 1.0259× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | cargo | 4.0 | 1.0 | 5.0 | 5.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 6.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 10.0 |
| tsdoc | cargo | 6.5 | 2.0 | 8.5 | 13.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 17.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | cargo | 24.0 | 7.0 | 31.0 | 31.0 |
| date-fns | npm | 32.0 | 8.0 | 40.0 | 39.0 |
| locales | native | 31.0 | 8.0 | 39.0 | 69.0 |
| locales | cargo | 35.0 | 10.0 | 45.0 | 86.0 |
| locales | npm | 51.0 | 12.0 | 63.0 | 113.0 |
