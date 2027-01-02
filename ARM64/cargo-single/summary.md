## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.420 | 1.283 | 1.782 | 7.38 | 1.04 |
| startup | cargo | 1.279 | 1.156 | 1.438 | 7.64 | 1.04 |
| startup | npm | 2.326 | 2.082 | 2.692 | 15.43 | 3.99 |
| jsonc | native | 7.752 | 7.228 | 9.207 | 16.61 | 43.40 |
| jsonc | cargo | 8.499 | 7.927 | 12.179 | 18.05 | 53.05 |
| jsonc | npm | 10.699 | 10.170 | 11.406 | 25.57 | 78.35 |
| tsdoc | native | 14.261 | 13.529 | 15.622 | 19.61 | 98.63 |
| tsdoc | cargo | 16.577 | 15.956 | 17.291 | 21.18 | 119.77 |
| tsdoc | npm | 21.112 | 20.392 | 21.423 | 27.44 | 177.38 |
| date-fns | native | 37.055 | 36.431 | 38.123 | 43.21 | 275.76 |
| date-fns | cargo | 43.378 | 41.254 | 71.011 | 37.60 | 335.91 |
| date-fns | npm | 54.970 | 54.406 | 72.567 | 38.98 | 495.99 |
| locales | native | 68.992 | 67.814 | 72.332 | 55.60 | 649.74 |
| locales | cargo | 84.787 | 83.879 | 88.953 | 49.30 | 773.08 |
| locales | npm | 112.424 | 111.519 | 114.357 | 50.64 | 1147.78 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.818× | 0.901× | 1.638× |
| jsonc | 1.259× | 1.096× | 1.380× |
| tsdoc | 1.274× | 1.162× | 1.480× |
| date-fns | 1.267× | 1.171× | 1.483× |
| locales | 1.326× | 1.229× | 1.630× |
| Geometric mean | 1.281× | 1.164× | 1.491× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.8238× | 2.0182× |
| jsonc | 1/36 | 1.2639× | 1.4168× |
| tsdoc | 0/36 | 1.2718× | 1.2958× |
| date-fns | 1/36 | 1.2646× | 1.0366× |
| locales | 0/36 | 1.3268× | 1.0273× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 3.0 |
| jsonc | cargo | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | npm | 3.0 | 1.0 | 4.0 | 4.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | cargo | 4.5 | 1.0 | 5.5 | 9.0 |
| tsdoc | npm | 5.0 | 1.5 | 6.5 | 11.0 |
| date-fns | native | 15.0 | 4.0 | 19.0 | 15.0 |
| date-fns | cargo | 17.0 | 5.0 | 22.0 | 19.0 |
| date-fns | npm | 21.0 | 5.0 | 26.0 | 23.0 |
| locales | native | 21.0 | 5.0 | 26.0 | 38.0 |
| locales | cargo | 24.0 | 6.0 | 30.0 | 50.0 |
| locales | npm | 33.0 | 8.0 | 41.0 | 65.0 |
