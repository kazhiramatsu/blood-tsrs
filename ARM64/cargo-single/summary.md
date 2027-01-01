## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.355 | 2.051 | 4.637 | 7.38 | 1.04 |
| startup | cargo | 2.115 | 1.864 | 2.243 | 7.64 | 1.04 |
| startup | npm | 3.803 | 3.369 | 4.074 | 15.16 | 3.99 |
| jsonc | native | 11.387 | 10.082 | 12.761 | 16.61 | 43.40 |
| jsonc | cargo | 12.194 | 11.609 | 12.966 | 18.04 | 53.04 |
| jsonc | npm | 15.657 | 15.011 | 16.223 | 25.54 | 78.44 |
| tsdoc | native | 21.357 | 19.689 | 22.744 | 19.61 | 98.63 |
| tsdoc | cargo | 24.342 | 23.542 | 27.202 | 22.42 | 119.71 |
| tsdoc | npm | 32.219 | 31.386 | 33.062 | 27.70 | 177.60 |
| date-fns | native | 55.298 | 52.829 | 56.702 | 43.39 | 275.77 |
| date-fns | cargo | 64.932 | 63.317 | 65.810 | 37.60 | 335.80 |
| date-fns | npm | 86.702 | 85.447 | 87.466 | 39.04 | 499.18 |
| locales | native | 112.214 | 111.314 | 113.543 | 55.59 | 649.74 |
| locales | cargo | 134.363 | 132.865 | 135.688 | 49.30 | 773.08 |
| locales | npm | 182.629 | 180.842 | 184.324 | 50.57 | 1152.59 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.798× | 0.898× | 1.615× |
| jsonc | 1.284× | 1.071× | 1.375× |
| tsdoc | 1.324× | 1.140× | 1.509× |
| date-fns | 1.335× | 1.174× | 1.568× |
| locales | 1.359× | 1.197× | 1.628× |
| Geometric mean | 1.325× | 1.145× | 1.517× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.7975× | 1.9834× |
| jsonc | 0/36 | 1.2884× | 1.4153× |
| tsdoc | 0/36 | 1.3215× | 1.2358× |
| date-fns | 0/36 | 1.3347× | 1.0382× |
| locales | 0/36 | 1.3608× | 1.0259× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | cargo | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 6.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 13.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 17.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | cargo | 24.0 | 7.0 | 31.0 | 30.0 |
| date-fns | npm | 33.0 | 8.0 | 41.0 | 39.0 |
| locales | native | 30.0 | 8.0 | 38.0 | 69.0 |
| locales | cargo | 35.0 | 10.0 | 45.0 | 84.0 |
| locales | npm | 51.0 | 12.0 | 63.0 | 113.0 |
