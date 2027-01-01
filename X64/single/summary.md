## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.427 | 2.002 | 5.538 | 8.35 | n/a |
| startup | npm | 3.910 | 3.322 | 4.657 | 17.42 | n/a |
| startup | simd128 | 3.741 | 3.471 | 8.114 | 17.35 | n/a |
| jsonc | native | 9.901 | 8.989 | 11.377 | 18.62 | n/a |
| jsonc | npm | 13.869 | 13.011 | 17.235 | 27.72 | n/a |
| jsonc | simd128 | 13.792 | 12.381 | 16.520 | 27.77 | n/a |
| tsdoc | native | 17.919 | 16.819 | 35.010 | 28.78 | n/a |
| tsdoc | npm | 26.206 | 24.183 | 31.580 | 30.11 | n/a |
| tsdoc | simd128 | 25.313 | 23.707 | 41.569 | 30.09 | n/a |
| date-fns | native | 46.207 | 42.228 | 90.945 | 46.02 | n/a |
| date-fns | npm | 69.115 | 64.970 | 86.659 | 41.02 | n/a |
| date-fns | simd128 | 67.676 | 63.686 | 80.563 | 41.06 | n/a |
| locales | native | 84.236 | 79.520 | 131.339 | 58.09 | n/a |
| locales | npm | 136.688 | 130.930 | 196.722 | 52.55 | n/a |
| locales | simd128 | 132.786 | 126.931 | 168.077 | 52.65 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.957× | 1.611× | 1.541× |
| jsonc | 0.994× | 1.401× | 1.393× |
| tsdoc | 0.966× | 1.462× | 1.413× |
| date-fns | 0.979× | 1.496× | 1.465× |
| locales | 0.971× | 1.623× | 1.576× |
| Geometric mean | 0.978× | 1.493× | 1.460× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 20/36 | 0.9763× | 0.9959× |
| jsonc | 25/36 | 0.9806× | 1.0018× |
| tsdoc | 23/36 | 0.9821× | 0.9993× |
| date-fns | 31/36 | 0.9741× | 1.0010× |
| locales | 31/36 | 0.9719× | 1.0019× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.10 | 4.11 | 1.003× |
| jsonc | 86.61 | 83.50 | 0.964× |
| tsdoc | 198.60 | 194.24 | 0.978× |
| date-fns | 554.86 | 536.01 | 0.966× |
| locales | 1285.94 | 1266.32 | 0.985× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | npm | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | simd128 | 3.0 | 2.0 | 5.0 | 4.0 |
| tsdoc | native | 5.0 | 2.0 | 7.0 | 8.0 |
| tsdoc | npm | 6.5 | 2.0 | 9.0 | 12.5 |
| tsdoc | simd128 | 6.0 | 2.0 | 8.0 | 12.0 |
| date-fns | native | 17.0 | 6.0 | 23.0 | 18.0 |
| date-fns | npm | 28.0 | 8.0 | 37.0 | 26.0 |
| date-fns | simd128 | 27.0 | 8.0 | 35.0 | 25.5 |
| locales | native | 26.0 | 9.0 | 35.0 | 45.0 |
| locales | npm | 44.0 | 13.0 | 58.0 | 74.5 |
| locales | simd128 | 42.0 | 13.0 | 55.0 | 73.0 |
