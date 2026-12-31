## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.254 | 1.952 | 3.634 | 7.38 | 1.04 |
| startup | cargo | 2.023 | 1.874 | 2.251 | 7.64 | 1.04 |
| startup | npm | 3.792 | 3.401 | 4.487 | 15.16 | 3.98 |
| jsonc | native | 11.167 | 9.827 | 12.075 | 16.61 | 43.40 |
| jsonc | cargo | 12.129 | 11.450 | 12.788 | 18.05 | 53.04 |
| jsonc | npm | 16.109 | 15.457 | 16.999 | 25.67 | 78.36 |
| tsdoc | native | 20.637 | 19.376 | 25.064 | 19.61 | 98.63 |
| tsdoc | cargo | 24.042 | 22.779 | 25.298 | 22.42 | 119.71 |
| tsdoc | npm | 32.268 | 31.545 | 32.788 | 28.02 | 177.50 |
| date-fns | native | 53.981 | 53.126 | 55.762 | 43.39 | 275.76 |
| date-fns | cargo | 63.769 | 62.862 | 64.909 | 37.60 | 335.80 |
| date-fns | npm | 86.125 | 85.203 | 86.951 | 39.10 | 498.87 |
| locales | native | 110.350 | 109.458 | 120.702 | 55.59 | 649.74 |
| locales | cargo | 132.888 | 131.306 | 142.803 | 49.30 | 773.08 |
| locales | npm | 182.280 | 180.689 | 194.813 | 50.57 | 1151.97 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.874× | 0.898× | 1.682× |
| jsonc | 1.328× | 1.086× | 1.443× |
| tsdoc | 1.342× | 1.165× | 1.564× |
| date-fns | 1.351× | 1.181× | 1.595× |
| locales | 1.372× | 1.204× | 1.652× |
| Geometric mean | 1.348× | 1.158× | 1.561× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.8537× | 1.9829× |
| jsonc | 0/36 | 1.3337× | 1.4222× |
| tsdoc | 0/36 | 1.3400× | 1.2503× |
| date-fns | 0/36 | 1.3516× | 1.0399× |
| locales | 0/36 | 1.3686× | 1.0258× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | cargo | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 6.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 10.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 13.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 17.0 |
| date-fns | native | 20.5 | 5.0 | 25.5 | 24.0 |
| date-fns | cargo | 23.0 | 7.0 | 30.0 | 29.0 |
| date-fns | npm | 32.0 | 8.0 | 40.0 | 39.0 |
| locales | native | 29.0 | 8.0 | 37.0 | 67.0 |
| locales | cargo | 34.0 | 10.0 | 44.0 | 83.0 |
| locales | npm | 50.0 | 12.0 | 62.0 | 112.0 |
