## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.487 | 2.168 | 4.632 | 7.38 | 1.04 |
| startup | npm | 3.853 | 3.391 | 6.189 | 15.16 | 3.99 |
| startup | simd128 | 3.791 | 3.283 | 4.113 | 15.41 | 4.00 |
| jsonc | native | 7.550 | 6.909 | 11.434 | 15.29 | 24.97 |
| jsonc | npm | 9.990 | 9.456 | 10.361 | 24.03 | 45.33 |
| jsonc | simd128 | 9.727 | 9.293 | 10.177 | 22.68 | 43.13 |
| tsdoc | native | 10.880 | 9.515 | 11.853 | 15.71 | 41.10 |
| tsdoc | npm | 14.810 | 14.354 | 15.284 | 25.53 | 74.24 |
| tsdoc | simd128 | 14.468 | 13.996 | 14.975 | 25.83 | 71.18 |
| date-fns | native | 32.039 | 30.452 | 37.438 | 36.61 | 159.68 |
| date-fns | npm | 47.366 | 46.940 | 48.005 | 35.63 | 288.90 |
| date-fns | simd128 | 45.903 | 45.489 | 46.389 | 35.66 | 276.31 |
| locales | native | 44.497 | 42.283 | 47.643 | 45.81 | 239.48 |
| locales | npm | 70.163 | 69.281 | 71.108 | 42.05 | 435.88 |
| locales | simd128 | 68.196 | 67.603 | 68.992 | 42.21 | 421.09 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.984× | 1.549× | 1.524× |
| jsonc | 0.974× | 1.323× | 1.288× |
| tsdoc | 0.977× | 1.361× | 1.330× |
| date-fns | 0.969× | 1.478× | 1.433× |
| locales | 0.972× | 1.577× | 1.533× |
| Geometric mean | 0.973× | 1.431× | 1.393× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 22/36 | 0.9759× | 1.0162× |
| jsonc | 27/36 | 0.9755× | 0.9438× |
| tsdoc | 32/36 | 0.9782× | 1.0116× |
| date-fns | 36/36 | 0.9695× | 1.0007× |
| locales | 36/36 | 0.9727× | 1.0036× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.99 | 4.00 | 1.003× |
| jsonc | 45.33 | 43.13 | 0.951× |
| tsdoc | 74.24 | 71.18 | 0.959× |
| date-fns | 288.90 | 276.31 | 0.956× |
| locales | 435.88 | 421.09 | 0.966× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | simd128 | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 0.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 0.0 |
| tsdoc | simd128 | 7.0 | 2.0 | 9.0 | 0.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 0.0 |
| date-fns | npm | 33.0 | 8.0 | 41.0 | 0.0 |
| date-fns | simd128 | 31.0 | 8.0 | 39.0 | 0.0 |
| locales | native | 30.0 | 8.0 | 38.0 | 0.0 |
| locales | npm | 50.0 | 12.0 | 62.0 | 0.0 |
| locales | simd128 | 48.0 | 12.0 | 60.0 | 0.0 |
