## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.527 | 2.049 | 3.173 | 8.37 | n/a |
| startup | cargo | 2.439 | 1.974 | 4.382 | 9.29 | n/a |
| startup | npm | 4.929 | 3.948 | 5.827 | 17.58 | n/a |
| jsonc | native | 12.505 | 10.889 | 14.947 | 17.41 | n/a |
| jsonc | cargo | 13.729 | 11.958 | 16.981 | 20.22 | n/a |
| jsonc | npm | 18.023 | 15.949 | 21.522 | 27.71 | n/a |
| tsdoc | native | 21.374 | 20.315 | 33.048 | 20.82 | n/a |
| tsdoc | cargo | 26.371 | 23.883 | 39.641 | 24.77 | n/a |
| tsdoc | npm | 33.943 | 30.862 | 42.287 | 30.10 | n/a |
| date-fns | native | 54.440 | 50.496 | 61.984 | 46.03 | n/a |
| date-fns | cargo | 66.615 | 63.767 | 71.118 | 40.00 | n/a |
| date-fns | npm | 84.473 | 82.928 | 91.926 | 41.22 | n/a |
| locales | native | 106.187 | 104.151 | 118.241 | 58.10 | n/a |
| locales | cargo | 132.305 | 127.163 | 141.238 | 51.65 | n/a |
| locales | npm | 179.583 | 176.908 | 185.649 | 52.75 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 2.021× | 0.965× | 1.951× |
| jsonc | 1.313× | 1.098× | 1.441× |
| tsdoc | 1.287× | 1.234× | 1.588× |
| date-fns | 1.268× | 1.224× | 1.552× |
| locales | 1.357× | 1.246× | 1.691× |
| Geometric mean | 1.306× | 1.199× | 1.565× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 2.0207× | 1.8937× |
| jsonc | 0/36 | 1.2821× | 1.3703× |
| tsdoc | 1/36 | 1.2884× | 1.2155× |
| date-fns | 0/36 | 1.2725× | 1.0305× |
| locales | 0/36 | 1.3615× | 1.0214× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | cargo | 5.0 | 1.0 | 6.0 | 5.0 |
| jsonc | npm | 5.0 | 2.0 | 7.0 | 6.0 |
| tsdoc | native | 6.0 | 2.0 | 9.0 | 10.5 |
| tsdoc | cargo | 8.0 | 2.0 | 10.0 | 13.0 |
| tsdoc | npm | 10.0 | 3.0 | 13.0 | 16.0 |
| date-fns | native | 21.0 | 6.0 | 28.0 | 22.0 |
| date-fns | cargo | 24.0 | 8.0 | 32.0 | 30.0 |
| date-fns | npm | 33.0 | 10.0 | 43.0 | 35.0 |
| locales | native | 32.0 | 10.0 | 42.0 | 59.0 |
| locales | cargo | 37.0 | 12.0 | 49.0 | 79.0 |
| locales | npm | 52.0 | 15.0 | 67.0 | 102.0 |
