## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.093 | 1.734 | 2.272 | 7.38 | 1.04 |
| startup | npm | 3.295 | 3.001 | 3.795 | 15.16 | 3.99 |
| startup | simd128 | 3.202 | 2.952 | 3.491 | 15.34 | 4.00 |
| jsonc | native | 10.566 | 9.288 | 11.452 | 16.61 | 43.40 |
| jsonc | npm | 14.458 | 13.963 | 15.105 | 25.46 | 78.46 |
| jsonc | simd128 | 14.078 | 13.657 | 14.838 | 25.68 | 76.25 |
| tsdoc | native | 20.581 | 18.519 | 21.299 | 25.83 | 98.63 |
| tsdoc | npm | 29.957 | 29.214 | 31.202 | 27.83 | 177.64 |
| tsdoc | simd128 | 29.483 | 28.816 | 30.344 | 27.99 | 174.56 |
| date-fns | native | 52.074 | 50.938 | 56.344 | 43.39 | 275.77 |
| date-fns | npm | 82.186 | 80.148 | 83.817 | 39.10 | 499.29 |
| date-fns | simd128 | 80.864 | 79.137 | 81.868 | 39.19 | 486.17 |
| locales | native | 107.329 | 106.092 | 109.207 | 55.59 | 649.74 |
| locales | npm | 177.335 | 175.011 | 180.447 | 50.64 | 1152.73 |
| locales | simd128 | 174.784 | 172.452 | 177.157 | 50.73 | 1137.88 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.972× | 1.574× | 1.530× |
| jsonc | 0.974× | 1.368× | 1.332× |
| tsdoc | 0.984× | 1.456× | 1.433× |
| date-fns | 0.984× | 1.578× | 1.553× |
| locales | 0.986× | 1.652× | 1.628× |
| Geometric mean | 0.982× | 1.510× | 1.482× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 24/36 | 0.9660× | 1.0119× |
| jsonc | 27/36 | 0.9714× | 1.0088× |
| tsdoc | 31/36 | 0.9847× | 1.0056× |
| date-fns | 33/36 | 0.9821× | 1.0023× |
| locales | 35/36 | 0.9865× | 1.0018× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.99 | 4.00 | 1.003× |
| jsonc | 78.46 | 76.25 | 0.972× |
| tsdoc | 177.64 | 174.56 | 0.983× |
| date-fns | 499.29 | 486.17 | 0.974× |
| locales | 1152.73 | 1137.88 | 0.987× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 5.0 |
| jsonc | simd128 | 4.0 | 1.0 | 5.0 | 5.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 10.0 |
| tsdoc | npm | 7.0 | 2.0 | 9.0 | 16.0 |
| tsdoc | simd128 | 7.0 | 2.0 | 9.0 | 16.0 |
| date-fns | native | 20.0 | 5.0 | 25.0 | 23.0 |
| date-fns | npm | 32.0 | 8.0 | 40.0 | 38.0 |
| date-fns | simd128 | 30.0 | 8.0 | 38.0 | 37.0 |
| locales | native | 29.0 | 7.0 | 36.0 | 66.0 |
| locales | npm | 49.0 | 12.0 | 61.0 | 109.0 |
| locales | simd128 | 47.0 | 12.0 | 59.0 | 109.0 |
