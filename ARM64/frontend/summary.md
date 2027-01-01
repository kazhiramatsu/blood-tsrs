## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.600 | 2.194 | 4.495 | 7.38 | 1.04 |
| startup | npm | 3.977 | 3.619 | 5.939 | 15.09 | 3.99 |
| startup | simd128 | 3.965 | 3.671 | 4.274 | 15.27 | 4.00 |
| jsonc | native | 7.852 | 7.148 | 13.762 | 15.29 | 24.97 |
| jsonc | npm | 10.122 | 9.669 | 10.534 | 23.97 | 45.33 |
| jsonc | simd128 | 9.907 | 9.340 | 10.440 | 24.34 | 43.13 |
| tsdoc | native | 11.204 | 9.571 | 12.055 | 15.71 | 41.10 |
| tsdoc | npm | 14.849 | 13.931 | 15.248 | 25.54 | 74.24 |
| tsdoc | simd128 | 14.487 | 14.108 | 15.177 | 25.82 | 71.18 |
| date-fns | native | 32.413 | 29.518 | 34.762 | 36.61 | 159.68 |
| date-fns | npm | 47.150 | 46.471 | 47.935 | 35.63 | 288.90 |
| date-fns | simd128 | 45.832 | 45.259 | 46.778 | 35.79 | 276.31 |
| locales | native | 44.223 | 41.983 | 48.173 | 45.79 | 239.48 |
| locales | npm | 69.193 | 68.585 | 70.081 | 42.05 | 435.88 |
| locales | simd128 | 67.870 | 66.759 | 68.897 | 42.21 | 421.09 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.997× | 1.530× | 1.525× |
| jsonc | 0.979× | 1.289× | 1.262× |
| tsdoc | 0.976× | 1.325× | 1.293× |
| date-fns | 0.972× | 1.455× | 1.414× |
| locales | 0.981× | 1.565× | 1.535× |
| Geometric mean | 0.977× | 1.404× | 1.372× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 21/36 | 0.9761× | 1.0119× |
| jsonc | 28/36 | 0.9852× | 1.0157× |
| tsdoc | 28/36 | 0.9801× | 1.0111× |
| date-fns | 36/36 | 0.9740× | 1.0044× |
| locales | 36/36 | 0.9801× | 1.0036× |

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
| date-fns | npm | 32.0 | 8.0 | 40.0 | 0.0 |
| date-fns | simd128 | 31.0 | 8.0 | 39.0 | 0.0 |
| locales | native | 31.0 | 8.0 | 39.0 | 0.0 |
| locales | npm | 50.0 | 12.0 | 62.0 | 0.0 |
| locales | simd128 | 48.0 | 12.0 | 60.0 | 0.0 |
