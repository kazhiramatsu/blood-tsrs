## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.767 | 1.564 | 2.504 | 8.35 | 1.43 |
| startup | cargo | 1.674 | 1.542 | 2.512 | 9.29 | 1.43 |
| startup | npm | 3.256 | 2.812 | 4.117 | 17.46 | 4.10 |
| jsonc | native | 6.687 | 5.985 | 9.174 | 16.01 | 27.13 |
| jsonc | cargo | 6.872 | 6.159 | 9.306 | 18.75 | 32.66 |
| jsonc | npm | 10.081 | 8.597 | 12.540 | 26.38 | 48.90 |
| tsdoc | native | 9.125 | 8.094 | 11.964 | 16.50 | 44.23 |
| tsdoc | cargo | 9.544 | 8.740 | 12.723 | 19.35 | 52.60 |
| tsdoc | npm | 13.897 | 11.921 | 17.201 | 28.35 | 80.24 |
| date-fns | native | 28.843 | 26.067 | 39.228 | 39.11 | 170.05 |
| date-fns | cargo | 31.547 | 29.643 | 42.832 | 36.22 | 206.40 |
| date-fns | npm | 40.642 | 37.684 | 50.585 | 38.04 | 310.49 |
| locales | native | 39.730 | 37.106 | 53.829 | 44.72 | 254.78 |
| locales | cargo | 43.944 | 41.661 | 54.202 | 41.67 | 309.71 |
| locales | npm | 59.123 | 56.513 | 73.001 | 44.59 | 469.36 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.945× | 0.947× | 1.843× |
| jsonc | 1.467× | 1.028× | 1.508× |
| tsdoc | 1.456× | 1.046× | 1.523× |
| date-fns | 1.288× | 1.094× | 1.409× |
| locales | 1.345× | 1.106× | 1.488× |
| Geometric mean | 1.387× | 1.068× | 1.481× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.8826× | 1.8784× |
| jsonc | 0/36 | 1.4251× | 1.4069× |
| tsdoc | 0/36 | 1.3332× | 1.4648× |
| date-fns | 1/36 | 1.2765× | 1.0503× |
| locales | 0/36 | 1.3389× | 1.0700× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | cargo | 3.0 | 1.0 | 5.0 | 0.0 |
| jsonc | npm | 4.0 | 2.0 | 6.0 | 0.0 |
| tsdoc | native | 5.0 | 2.0 | 7.0 | 0.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | npm | 8.0 | 2.5 | 10.0 | 0.0 |
| date-fns | native | 18.0 | 6.0 | 24.0 | 0.0 |
| date-fns | cargo | 20.0 | 7.0 | 27.0 | 0.0 |
| date-fns | npm | 26.0 | 8.0 | 35.0 | 0.0 |
| locales | native | 26.0 | 9.0 | 35.0 | 0.0 |
| locales | cargo | 29.0 | 10.0 | 39.0 | 0.0 |
| locales | npm | 39.0 | 12.0 | 51.0 | 0.0 |
