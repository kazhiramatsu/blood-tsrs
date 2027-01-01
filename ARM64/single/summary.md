## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.475 | 2.035 | 3.219 | 7.38 | 1.04 |
| startup | npm | 3.809 | 3.485 | 6.106 | 15.09 | 3.99 |
| startup | simd128 | 3.737 | 3.495 | 4.018 | 15.27 | 4.00 |
| jsonc | native | 11.462 | 10.372 | 12.617 | 16.61 | 43.40 |
| jsonc | npm | 15.598 | 15.075 | 16.125 | 25.54 | 78.44 |
| jsonc | simd128 | 15.380 | 14.784 | 16.239 | 25.63 | 76.19 |
| tsdoc | native | 22.198 | 19.869 | 23.502 | 25.84 | 98.63 |
| tsdoc | npm | 31.844 | 31.398 | 32.559 | 27.89 | 177.60 |
| tsdoc | simd128 | 31.544 | 30.910 | 32.260 | 27.99 | 174.49 |
| date-fns | native | 55.795 | 53.329 | 57.122 | 43.39 | 275.76 |
| date-fns | npm | 86.447 | 84.899 | 87.703 | 39.04 | 499.18 |
| date-fns | simd128 | 84.933 | 83.213 | 86.774 | 39.19 | 485.83 |
| locales | native | 112.494 | 110.615 | 115.660 | 55.65 | 649.75 |
| locales | npm | 181.568 | 180.155 | 183.407 | 50.57 | 1152.59 |
| locales | simd128 | 178.997 | 177.304 | 180.541 | 50.86 | 1137.73 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.981× | 1.539× | 1.510× |
| jsonc | 0.986× | 1.361× | 1.342× |
| tsdoc | 0.991× | 1.435× | 1.421× |
| date-fns | 0.982× | 1.549× | 1.522× |
| locales | 0.986× | 1.614× | 1.591× |
| Geometric mean | 0.986× | 1.486× | 1.466× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 22/36 | 0.9869× | 1.0119× |
| jsonc | 28/36 | 0.9834× | 1.0035× |
| tsdoc | 35/36 | 0.9882× | 1.0035× |
| date-fns | 36/36 | 0.9813× | 1.0040× |
| locales | 36/36 | 0.9864× | 1.0057× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.99 | 4.00 | 1.003× |
| jsonc | 78.44 | 76.19 | 0.971× |
| tsdoc | 177.60 | 174.49 | 0.982× |
| date-fns | 499.18 | 485.83 | 0.973× |
| locales | 1152.59 | 1137.73 | 0.987× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 4.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 6.0 |
| jsonc | simd128 | 4.0 | 1.0 | 5.0 | 6.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 17.0 |
| tsdoc | simd128 | 7.0 | 2.0 | 9.0 | 17.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | npm | 32.0 | 8.0 | 40.0 | 39.0 |
| date-fns | simd128 | 31.0 | 8.0 | 39.0 | 39.0 |
| locales | native | 31.0 | 8.0 | 39.0 | 68.0 |
| locales | npm | 50.0 | 12.0 | 62.0 | 112.0 |
| locales | simd128 | 49.0 | 12.0 | 61.0 | 111.0 |
