## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.596 | 1.362 | 1.759 | 7.38 | 1.04 |
| startup | npm | 2.447 | 2.143 | 2.898 | 15.43 | 3.99 |
| startup | simd128 | 2.424 | 2.214 | 2.784 | 15.08 | 4.00 |
| jsonc | native | 7.932 | 7.222 | 8.907 | 16.61 | 43.39 |
| jsonc | npm | 10.588 | 10.249 | 11.705 | 25.54 | 78.35 |
| jsonc | simd128 | 10.548 | 9.993 | 10.970 | 25.63 | 76.28 |
| tsdoc | native | 15.182 | 13.559 | 17.697 | 25.84 | 98.63 |
| tsdoc | npm | 21.185 | 20.847 | 21.727 | 27.90 | 177.38 |
| tsdoc | simd128 | 21.081 | 20.375 | 21.628 | 27.46 | 174.46 |
| date-fns | native | 37.109 | 35.040 | 40.279 | 43.38 | 275.76 |
| date-fns | npm | 55.253 | 54.338 | 56.184 | 38.98 | 495.99 |
| date-fns | simd128 | 54.290 | 53.569 | 55.156 | 39.19 | 483.58 |
| locales | native | 69.319 | 68.251 | 73.824 | 55.59 | 649.74 |
| locales | npm | 112.946 | 112.060 | 113.829 | 50.64 | 1147.78 |
| locales | simd128 | 111.948 | 111.289 | 113.049 | 50.86 | 1134.04 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.991× | 1.533× | 1.519× |
| jsonc | 0.996× | 1.335× | 1.330× |
| tsdoc | 0.995× | 1.395× | 1.389× |
| date-fns | 0.983× | 1.489× | 1.463× |
| locales | 0.991× | 1.629× | 1.615× |
| Geometric mean | 0.991× | 1.458× | 1.445× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 19/36 | 0.9964× | 0.9774× |
| jsonc | 26/36 | 0.9868× | 1.0034× |
| tsdoc | 27/36 | 0.9914× | 0.9843× |
| date-fns | 35/36 | 0.9830× | 1.0056× |
| locales | 34/36 | 0.9908× | 1.0044× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.99 | 4.00 | 1.002× |
| jsonc | 78.35 | 76.28 | 0.974× |
| tsdoc | 177.38 | 174.46 | 0.984× |
| date-fns | 495.99 | 483.58 | 0.975× |
| locales | 1147.78 | 1134.04 | 0.988× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 2.0 | 1.0 | 3.0 | 3.0 |
| jsonc | npm | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | simd128 | 3.0 | 1.0 | 4.0 | 4.0 |
| tsdoc | native | 4.0 | 1.0 | 5.0 | 7.0 |
| tsdoc | npm | 5.0 | 1.0 | 6.0 | 11.0 |
| tsdoc | simd128 | 5.0 | 2.0 | 7.0 | 11.0 |
| date-fns | native | 15.0 | 4.0 | 19.0 | 15.0 |
| date-fns | npm | 22.0 | 5.0 | 27.0 | 23.0 |
| date-fns | simd128 | 20.0 | 5.0 | 25.0 | 23.0 |
| locales | native | 22.0 | 5.0 | 27.0 | 38.0 |
| locales | npm | 33.0 | 8.0 | 41.0 | 65.0 |
| locales | simd128 | 32.0 | 8.0 | 40.0 | 65.0 |
