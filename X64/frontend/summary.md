## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.640 | 1.467 | 2.276 | 8.42 | 1.43 |
| startup | npm | 2.698 | 2.373 | 3.707 | 17.40 | 4.10 |
| startup | simd128 | 2.785 | 2.416 | 3.482 | 17.60 | 4.11 |
| jsonc | native | 5.906 | 5.060 | 8.259 | 16.03 | 27.13 |
| jsonc | npm | 8.175 | 6.919 | 10.858 | 26.68 | 48.86 |
| jsonc | simd128 | 7.835 | 6.735 | 9.739 | 26.88 | 45.90 |
| tsdoc | native | 7.845 | 7.237 | 11.457 | 16.88 | 44.29 |
| tsdoc | npm | 11.483 | 10.669 | 14.987 | 28.32 | 80.34 |
| tsdoc | simd128 | 11.867 | 10.356 | 14.657 | 28.51 | 76.29 |
| date-fns | native | 23.885 | 22.445 | 30.638 | 39.12 | 170.05 |
| date-fns | npm | 34.914 | 33.501 | 42.783 | 37.96 | 313.14 |
| date-fns | simd128 | 33.726 | 32.118 | 44.714 | 38.18 | 296.02 |
| locales | native | 33.049 | 30.995 | 43.224 | 47.28 | 254.78 |
| locales | npm | 50.330 | 48.632 | 60.478 | 44.41 | 473.60 |
| locales | simd128 | 48.688 | 46.763 | 65.157 | 44.70 | 454.97 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.032× | 1.645× | 1.698× |
| jsonc | 0.958× | 1.384× | 1.327× |
| tsdoc | 1.033× | 1.464× | 1.513× |
| date-fns | 0.966× | 1.462× | 1.412× |
| locales | 0.967× | 1.523× | 1.473× |
| Geometric mean | 0.981× | 1.457× | 1.429× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 19/36 | 0.9910× | 1.0115× |
| jsonc | 25/36 | 0.9591× | 1.0078× |
| tsdoc | 21/36 | 0.9779× | 1.0066× |
| date-fns | 23/36 | 0.9672× | 1.0060× |
| locales | 23/36 | 0.9648× | 1.0065× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.09 | 4.11 | 1.003× |
| jsonc | 49.09 | 46.13 | 0.940× |
| tsdoc | 80.94 | 76.88 | 0.950× |
| date-fns | 314.65 | 297.51 | 0.946× |
| locales | 476.18 | 457.54 | 0.961× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | simd128 | 3.0 | 1.0 | 4.0 | 0.0 |
| tsdoc | native | 4.5 | 1.0 | 6.0 | 0.0 |
| tsdoc | npm | 6.0 | 2.0 | 8.0 | 0.0 |
| tsdoc | simd128 | 6.0 | 2.0 | 8.0 | 0.0 |
| date-fns | native | 15.0 | 5.0 | 20.0 | 0.0 |
| date-fns | npm | 24.0 | 6.0 | 30.0 | 0.0 |
| date-fns | simd128 | 22.5 | 6.0 | 28.5 | 0.0 |
| locales | native | 23.0 | 7.0 | 29.5 | 0.0 |
| locales | npm | 36.0 | 9.0 | 45.0 | 0.0 |
| locales | simd128 | 35.0 | 9.0 | 44.0 | 0.0 |
