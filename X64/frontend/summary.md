## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.930 | 2.323 | 3.477 | 8.25 | n/a |
| startup | npm | 5.282 | 4.571 | 6.612 | 16.56 | n/a |
| startup | simd128 | 5.113 | 4.295 | 6.254 | 16.45 | n/a |
| jsonc | native | 10.145 | 8.558 | 12.835 | 15.88 | n/a |
| jsonc | npm | 13.810 | 12.238 | 18.177 | 26.82 | n/a |
| jsonc | simd128 | 14.127 | 12.288 | 17.392 | 27.11 | n/a |
| tsdoc | native | 13.507 | 11.509 | 17.041 | 16.37 | n/a |
| tsdoc | npm | 20.536 | 18.626 | 26.643 | 28.21 | n/a |
| tsdoc | simd128 | 21.069 | 18.234 | 25.908 | 28.39 | n/a |
| date-fns | native | 39.126 | 35.703 | 48.927 | 39.00 | n/a |
| date-fns | npm | 63.603 | 62.363 | 80.028 | 37.91 | n/a |
| date-fns | simd128 | 62.114 | 60.227 | 76.504 | 38.16 | n/a |
| locales | native | 56.024 | 53.401 | 72.531 | 48.02 | n/a |
| locales | npm | 93.712 | 92.163 | 105.149 | 44.40 | n/a |
| locales | simd128 | 91.709 | 89.890 | 102.416 | 44.68 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.968× | 1.803× | 1.745× |
| jsonc | 1.023× | 1.361× | 1.392× |
| tsdoc | 1.026× | 1.520× | 1.560× |
| date-fns | 0.977× | 1.626× | 1.588× |
| locales | 0.979× | 1.673× | 1.637× |
| Geometric mean | 1.001× | 1.540× | 1.541× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 24/36 | 0.9197× | 0.9933× |
| jsonc | 20/36 | 0.9952× | 1.0107× |
| tsdoc | 22/36 | 0.9706× | 1.0063× |
| date-fns | 27/36 | 0.9676× | 1.0068× |
| locales | 31/36 | 0.9786× | 1.0063× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.10 | 4.11 | 1.003× |
| jsonc | 49.11 | 46.10 | 0.939× |
| tsdoc | 80.97 | 76.81 | 0.949× |
| date-fns | 314.85 | 297.32 | 0.944× |
| locales | 476.52 | 457.12 | 0.959× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 5.0 | 2.0 | 7.0 | 0.0 |
| jsonc | npm | 6.0 | 2.0 | 8.5 | 0.0 |
| jsonc | simd128 | 6.0 | 3.0 | 9.0 | 0.0 |
| tsdoc | native | 8.0 | 2.0 | 10.0 | 0.0 |
| tsdoc | npm | 11.5 | 3.0 | 14.5 | 0.0 |
| tsdoc | simd128 | 12.0 | 3.0 | 15.0 | 0.0 |
| date-fns | native | 26.0 | 8.0 | 34.0 | 0.0 |
| date-fns | npm | 45.0 | 10.0 | 55.0 | 0.0 |
| date-fns | simd128 | 43.0 | 10.0 | 53.0 | 0.0 |
| locales | native | 40.0 | 10.0 | 50.0 | 0.0 |
| locales | npm | 71.0 | 15.0 | 86.5 | 0.0 |
| locales | simd128 | 69.0 | 15.0 | 84.0 | 0.0 |
