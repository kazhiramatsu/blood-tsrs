## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.786 | 2.420 | 3.463 | 8.22 | n/a |
| startup | npm | 5.207 | 4.477 | 6.521 | 16.53 | n/a |
| startup | simd128 | 5.361 | 4.582 | 6.355 | 16.45 | n/a |
| jsonc | native | 14.615 | 12.584 | 18.007 | 17.30 | n/a |
| jsonc | npm | 21.999 | 19.149 | 27.755 | 27.63 | n/a |
| jsonc | simd128 | 21.946 | 19.198 | 27.011 | 27.73 | n/a |
| tsdoc | native | 26.788 | 25.621 | 37.285 | 28.65 | n/a |
| tsdoc | npm | 41.628 | 39.826 | 51.939 | 30.21 | n/a |
| tsdoc | simd128 | 41.951 | 39.299 | 51.789 | 30.13 | n/a |
| date-fns | native | 68.632 | 65.213 | 76.756 | 45.85 | n/a |
| date-fns | npm | 110.960 | 108.548 | 122.231 | 41.08 | n/a |
| date-fns | simd128 | 108.831 | 106.865 | 119.299 | 41.12 | n/a |
| locales | native | 132.487 | 129.716 | 140.264 | 58.12 | n/a |
| locales | npm | 228.659 | 225.956 | 236.783 | 52.62 | n/a |
| locales | simd128 | 226.683 | 224.005 | 235.206 | 52.64 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.029× | 1.869× | 1.924× |
| jsonc | 0.998× | 1.505× | 1.502× |
| tsdoc | 1.008× | 1.554× | 1.566× |
| date-fns | 0.981× | 1.617× | 1.586× |
| locales | 0.991× | 1.726× | 1.711× |
| Geometric mean | 0.994× | 1.598× | 1.589× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 17/36 | 1.0113× | 0.9949× |
| jsonc | 20/36 | 0.9836× | 1.0036× |
| tsdoc | 20/36 | 0.9970× | 0.9976× |
| date-fns | 31/36 | 0.9801× | 1.0009× |
| locales | 26/36 | 0.9922× | 1.0004× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.10 | 4.11 | 1.003× |
| jsonc | 86.59 | 83.49 | 0.964× |
| tsdoc | 198.55 | 194.27 | 0.978× |
| date-fns | 554.94 | 536.23 | 0.966× |
| locales | 1285.39 | 1266.48 | 0.985× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 5.0 | 1.0 | 6.0 | 5.0 |
| jsonc | npm | 6.0 | 2.5 | 9.0 | 7.0 |
| jsonc | simd128 | 5.0 | 2.0 | 8.0 | 7.5 |
| tsdoc | native | 8.0 | 2.0 | 10.0 | 12.0 |
| tsdoc | npm | 11.0 | 3.0 | 14.0 | 21.0 |
| tsdoc | simd128 | 11.0 | 3.0 | 14.0 | 21.0 |
| date-fns | native | 26.0 | 8.0 | 34.0 | 29.0 |
| date-fns | npm | 45.0 | 10.0 | 55.0 | 47.0 |
| date-fns | simd128 | 44.0 | 10.0 | 54.0 | 47.0 |
| locales | native | 40.0 | 10.0 | 51.0 | 76.0 |
| locales | npm | 70.0 | 15.0 | 85.0 | 134.0 |
| locales | simd128 | 68.0 | 16.0 | 84.0 | 134.0 |
