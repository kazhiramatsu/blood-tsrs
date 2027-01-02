## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.681 | 2.165 | 3.376 | 8.35 | n/a |
| startup | npm | 4.833 | 3.903 | 5.439 | 17.54 | n/a |
| startup | simd128 | 4.484 | 3.889 | 5.540 | 17.85 | n/a |
| jsonc | native | 8.249 | 7.058 | 11.201 | 16.03 | n/a |
| jsonc | npm | 11.808 | 10.438 | 16.296 | 26.96 | n/a |
| jsonc | simd128 | 11.538 | 10.140 | 14.333 | 27.28 | n/a |
| tsdoc | native | 11.388 | 9.933 | 13.670 | 16.52 | n/a |
| tsdoc | npm | 16.403 | 14.989 | 20.443 | 28.45 | n/a |
| tsdoc | simd128 | 16.486 | 14.442 | 20.385 | 28.61 | n/a |
| date-fns | native | 32.678 | 30.603 | 41.477 | 39.11 | n/a |
| date-fns | npm | 49.569 | 48.262 | 59.673 | 38.05 | n/a |
| date-fns | simd128 | 48.391 | 47.063 | 56.185 | 38.27 | n/a |
| locales | native | 46.795 | 43.952 | 57.735 | 48.12 | n/a |
| locales | npm | 77.454 | 74.787 | 84.413 | 44.68 | n/a |
| locales | simd128 | 75.339 | 73.304 | 82.077 | 44.81 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.928× | 1.803× | 1.673× |
| jsonc | 0.977× | 1.432× | 1.399× |
| tsdoc | 1.005× | 1.440× | 1.448× |
| date-fns | 0.976× | 1.517× | 1.481× |
| locales | 0.973× | 1.655× | 1.610× |
| Geometric mean | 0.983× | 1.508× | 1.482× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 22/36 | 0.9681× | 1.0177× |
| jsonc | 25/36 | 0.9498× | 1.0118× |
| tsdoc | 22/36 | 0.9900× | 1.0054× |
| date-fns | 28/36 | 0.9776× | 1.0057× |
| locales | 28/36 | 0.9709× | 1.0028× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.10 | 4.11 | 1.003× |
| jsonc | 49.02 | 46.05 | 0.939× |
| tsdoc | 80.69 | 76.57 | 0.949× |
| date-fns | 311.24 | 293.84 | 0.944× |
| locales | 470.72 | 451.58 | 0.959× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | npm | 5.0 | 2.0 | 6.5 | 0.0 |
| jsonc | simd128 | 4.5 | 2.0 | 7.0 | 0.0 |
| tsdoc | native | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | npm | 9.0 | 3.0 | 12.0 | 0.0 |
| tsdoc | simd128 | 9.0 | 3.0 | 12.0 | 0.0 |
| date-fns | native | 21.0 | 6.0 | 28.0 | 0.0 |
| date-fns | npm | 33.0 | 10.0 | 43.0 | 0.0 |
| date-fns | simd128 | 31.0 | 10.0 | 41.0 | 0.0 |
| locales | native | 32.0 | 10.0 | 42.0 | 0.0 |
| locales | npm | 53.0 | 15.0 | 68.0 | 0.0 |
| locales | simd128 | 51.0 | 14.0 | 65.0 | 0.0 |
