## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.625 | 1.493 | 2.500 | 8.42 | 1.43 |
| startup | npm | 2.802 | 2.440 | 3.812 | 17.39 | 4.10 |
| startup | simd128 | 2.715 | 2.465 | 4.171 | 17.67 | 4.11 |
| jsonc | native | 9.506 | 8.407 | 12.837 | 17.43 | 47.78 |
| jsonc | npm | 12.988 | 11.952 | 17.176 | 27.75 | 86.20 |
| jsonc | simd128 | 12.994 | 11.827 | 16.547 | 27.82 | 83.29 |
| tsdoc | native | 18.213 | 16.525 | 23.831 | 28.75 | 108.37 |
| tsdoc | npm | 25.729 | 24.332 | 35.736 | 30.15 | 197.71 |
| tsdoc | simd128 | 26.095 | 24.123 | 36.502 | 30.03 | 193.49 |
| date-fns | native | 45.295 | 43.079 | 55.375 | 46.06 | 298.58 |
| date-fns | npm | 66.113 | 62.900 | 75.495 | 41.06 | 552.51 |
| date-fns | simd128 | 64.510 | 61.553 | 74.900 | 41.08 | 534.17 |
| locales | native | 91.223 | 85.526 | 109.923 | 58.10 | 705.59 |
| locales | npm | 143.030 | 139.450 | 152.816 | 52.63 | 1280.64 |
| locales | simd128 | 141.412 | 138.464 | 148.685 | 52.61 | 1262.01 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.969× | 1.725× | 1.671× |
| jsonc | 1.000× | 1.366× | 1.367× |
| tsdoc | 1.014× | 1.413× | 1.433× |
| date-fns | 0.976× | 1.460× | 1.424× |
| locales | 0.989× | 1.568× | 1.550× |
| Geometric mean | 0.995× | 1.450× | 1.442× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 17/36 | 1.0094× | 1.0159× |
| jsonc | 24/36 | 0.9849× | 1.0027× |
| tsdoc | 19/36 | 0.9977× | 0.9959× |
| date-fns | 30/36 | 0.9764× | 1.0005× |
| locales | 29/36 | 0.9905× | 0.9997× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.09 | 4.11 | 1.003× |
| jsonc | 86.60 | 83.65 | 0.966× |
| tsdoc | 198.60 | 194.45 | 0.979× |
| date-fns | 554.84 | 536.54 | 0.967× |
| locales | 1286.10 | 1267.60 | 0.986× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | simd128 | 3.0 | 1.0 | 5.0 | 5.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 9.0 |
| tsdoc | npm | 6.0 | 2.0 | 8.5 | 13.0 |
| tsdoc | simd128 | 7.0 | 2.0 | 10.0 | 13.0 |
| date-fns | native | 17.0 | 6.0 | 23.0 | 19.0 |
| date-fns | npm | 25.0 | 7.0 | 33.0 | 28.0 |
| date-fns | simd128 | 24.0 | 8.0 | 32.0 | 28.0 |
| locales | native | 25.0 | 9.0 | 34.0 | 53.0 |
| locales | npm | 39.0 | 12.0 | 51.0 | 86.0 |
| locales | simd128 | 37.0 | 12.0 | 49.0 | 87.0 |
