## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.355 | 2.054 | 2.935 | 7.38 | 1.04 |
| startup | cargo | 2.091 | 1.901 | 2.222 | 7.64 | 1.04 |
| startup | npm | 3.746 | 3.338 | 4.014 | 15.09 | 3.99 |
| jsonc | native | 7.672 | 6.603 | 9.587 | 15.29 | 24.97 |
| jsonc | cargo | 7.739 | 7.246 | 9.171 | 16.79 | 30.49 |
| jsonc | npm | 9.965 | 9.370 | 10.580 | 23.96 | 45.33 |
| tsdoc | native | 10.446 | 9.232 | 11.183 | 15.71 | 41.10 |
| tsdoc | cargo | 11.200 | 10.326 | 14.425 | 17.22 | 49.37 |
| tsdoc | npm | 14.483 | 14.043 | 15.272 | 25.53 | 74.24 |
| date-fns | native | 31.234 | 28.670 | 32.845 | 36.61 | 159.68 |
| date-fns | cargo | 34.813 | 32.625 | 36.150 | 33.90 | 194.53 |
| date-fns | npm | 46.615 | 45.825 | 47.486 | 35.63 | 288.90 |
| locales | native | 43.765 | 41.790 | 45.710 | 45.80 | 239.48 |
| locales | cargo | 49.854 | 47.650 | 51.223 | 39.39 | 290.41 |
| locales | npm | 69.077 | 68.090 | 71.038 | 42.05 | 435.88 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.791× | 0.888× | 1.591× |
| jsonc | 1.288× | 1.009× | 1.299× |
| tsdoc | 1.293× | 1.072× | 1.386× |
| date-fns | 1.339× | 1.115× | 1.492× |
| locales | 1.386× | 1.139× | 1.578× |
| Geometric mean | 1.326× | 1.083× | 1.435× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.7643× | 1.9748× |
| jsonc | 0/36 | 1.2882× | 1.4272× |
| tsdoc | 0/36 | 1.2856× | 1.4829× |
| date-fns | 0/36 | 1.3347× | 1.0510× |
| locales | 0/36 | 1.3825× | 1.0678× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | cargo | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 0.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 0.0 |
| date-fns | cargo | 24.0 | 7.0 | 31.0 | 0.0 |
| date-fns | npm | 32.0 | 8.0 | 40.0 | 0.0 |
| locales | native | 30.0 | 8.0 | 38.0 | 0.0 |
| locales | cargo | 35.0 | 10.0 | 45.0 | 1.0 |
| locales | npm | 50.0 | 12.0 | 62.0 | 0.0 |
