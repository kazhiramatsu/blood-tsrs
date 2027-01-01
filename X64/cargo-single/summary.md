## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.046 | 1.757 | 3.083 | 8.43 | n/a |
| startup | cargo | 1.876 | 1.687 | 2.915 | 9.32 | n/a |
| startup | npm | 3.906 | 3.173 | 5.338 | 17.22 | n/a |
| jsonc | native | 14.603 | 11.695 | 19.457 | 17.41 | n/a |
| jsonc | cargo | 16.040 | 13.434 | 22.636 | 20.21 | n/a |
| jsonc | npm | 21.190 | 16.871 | 26.429 | 27.75 | n/a |
| tsdoc | native | 24.632 | 22.805 | 32.948 | 20.82 | n/a |
| tsdoc | cargo | 26.992 | 25.728 | 39.466 | 24.77 | n/a |
| tsdoc | npm | 35.634 | 32.106 | 45.420 | 30.01 | n/a |
| date-fns | native | 57.931 | 55.894 | 74.640 | 46.02 | n/a |
| date-fns | cargo | 70.062 | 65.983 | 78.475 | 39.94 | n/a |
| date-fns | npm | 85.518 | 83.145 | 97.346 | 41.05 | n/a |
| locales | native | 118.361 | 115.001 | 132.504 | 58.11 | n/a |
| locales | cargo | 142.940 | 138.031 | 155.726 | 51.67 | n/a |
| locales | npm | 183.185 | 179.082 | 196.768 | 52.59 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 2.082× | 0.917× | 1.909× |
| jsonc | 1.321× | 1.098× | 1.451× |
| tsdoc | 1.320× | 1.096× | 1.447× |
| date-fns | 1.221× | 1.209× | 1.476× |
| locales | 1.282× | 1.208× | 1.548× |
| Geometric mean | 1.285× | 1.151× | 1.480× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 2.0390× | 1.8479× |
| jsonc | 4/36 | 1.2650× | 1.3735× |
| tsdoc | 1/36 | 1.3153× | 1.2119× |
| date-fns | 0/36 | 1.2263× | 1.0279× |
| locales | 0/36 | 1.2848× | 1.0179× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 6.0 | 5.0 |
| jsonc | cargo | 5.0 | 2.0 | 6.0 | 5.5 |
| jsonc | npm | 5.0 | 2.0 | 7.5 | 6.0 |
| tsdoc | native | 8.0 | 2.0 | 10.0 | 11.0 |
| tsdoc | cargo | 8.0 | 2.0 | 10.0 | 14.0 |
| tsdoc | npm | 11.0 | 3.0 | 14.0 | 17.0 |
| date-fns | native | 23.0 | 7.0 | 30.0 | 24.0 |
| date-fns | cargo | 26.0 | 9.0 | 35.0 | 31.0 |
| date-fns | npm | 34.0 | 9.0 | 43.0 | 35.0 |
| locales | native | 34.0 | 10.0 | 43.0 | 69.0 |
| locales | cargo | 38.0 | 12.0 | 50.0 | 87.0 |
| locales | npm | 51.0 | 14.0 | 65.0 | 110.0 |
