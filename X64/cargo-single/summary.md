## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.892 | 1.520 | 2.560 | 8.40 | 1.43 |
| startup | cargo | 1.783 | 1.451 | 3.006 | 9.33 | 1.43 |
| startup | npm | 3.183 | 2.732 | 4.579 | 17.41 | 4.10 |
| jsonc | native | 10.493 | 8.937 | 13.079 | 17.41 | 47.78 |
| jsonc | cargo | 10.931 | 10.176 | 15.342 | 20.17 | 57.81 |
| jsonc | npm | 14.338 | 12.398 | 19.213 | 27.67 | 86.20 |
| tsdoc | native | 18.719 | 17.426 | 24.767 | 20.76 | 108.37 |
| tsdoc | cargo | 20.667 | 19.898 | 27.727 | 23.69 | 131.11 |
| tsdoc | npm | 27.588 | 25.086 | 36.041 | 29.84 | 197.71 |
| date-fns | native | 45.578 | 43.612 | 54.817 | 46.09 | 298.58 |
| date-fns | cargo | 53.067 | 50.009 | 69.280 | 39.91 | 362.57 |
| date-fns | npm | 67.605 | 66.320 | 73.313 | 41.05 | 552.51 |
| locales | native | 93.638 | 91.257 | 103.602 | 58.10 | 705.59 |
| locales | cargo | 109.508 | 107.669 | 124.781 | 51.63 | 843.55 |
| locales | npm | 144.827 | 142.957 | 154.711 | 52.62 | 1280.64 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 1.786× | 0.942× | 1.683× |
| jsonc | 1.312× | 1.042× | 1.366× |
| tsdoc | 1.335× | 1.104× | 1.474× |
| date-fns | 1.274× | 1.164× | 1.483× |
| locales | 1.323× | 1.169× | 1.547× |
| Geometric mean | 1.311× | 1.119× | 1.466× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 1.8114× | 1.8659× |
| jsonc | 2/36 | 1.3061× | 1.3719× |
| tsdoc | 2/36 | 1.2853× | 1.2595× |
| date-fns | 0/36 | 1.2714× | 1.0286× |
| locales | 0/36 | 1.3234× | 1.0191× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | cargo | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | npm | 4.0 | 2.0 | 6.0 | 5.0 |
| tsdoc | native | 5.0 | 2.0 | 7.0 | 9.0 |
| tsdoc | cargo | 6.0 | 2.0 | 8.0 | 11.0 |
| tsdoc | npm | 7.5 | 3.0 | 10.0 | 13.0 |
| date-fns | native | 17.0 | 6.0 | 23.0 | 19.0 |
| date-fns | cargo | 19.0 | 7.0 | 26.0 | 23.0 |
| date-fns | npm | 26.0 | 8.0 | 33.5 | 28.0 |
| locales | native | 25.0 | 9.0 | 34.0 | 54.0 |
| locales | cargo | 28.5 | 10.0 | 38.0 | 66.0 |
| locales | npm | 39.0 | 12.0 | 51.0 | 86.0 |
