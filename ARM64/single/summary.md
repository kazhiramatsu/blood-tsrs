## Full check on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.315 | 1.933 | 2.624 | 7.38 | 1.04 |
| startup | npm | 3.579 | 3.126 | 3.944 | 15.29 | 3.99 |
| startup | simd128 | 3.533 | 3.259 | 3.757 | 15.21 | 4.00 |
| jsonc | native | 11.365 | 10.350 | 12.259 | 16.61 | 43.40 |
| jsonc | npm | 15.446 | 14.589 | 15.927 | 25.54 | 78.44 |
| jsonc | simd128 | 15.125 | 14.449 | 15.643 | 25.63 | 76.19 |
| tsdoc | native | 21.692 | 19.915 | 23.258 | 25.84 | 98.63 |
| tsdoc | npm | 32.182 | 31.135 | 33.725 | 27.90 | 177.60 |
| tsdoc | simd128 | 31.568 | 30.998 | 32.703 | 27.99 | 174.49 |
| date-fns | native | 56.644 | 53.099 | 59.404 | 43.39 | 275.76 |
| date-fns | npm | 88.698 | 86.749 | 91.215 | 39.04 | 499.18 |
| date-fns | simd128 | 86.575 | 84.728 | 88.975 | 39.19 | 485.83 |
| locales | native | 114.033 | 112.216 | 118.125 | 55.71 | 649.75 |
| locales | npm | 186.777 | 184.849 | 188.759 | 50.57 | 1152.59 |
| locales | simd128 | 184.463 | 181.611 | 186.020 | 50.86 | 1137.73 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.987× | 1.546× | 1.526× |
| jsonc | 0.979× | 1.359× | 1.331× |
| tsdoc | 0.981× | 1.484× | 1.455× |
| date-fns | 0.976× | 1.566× | 1.528× |
| locales | 0.988× | 1.638× | 1.618× |
| Geometric mean | 0.981× | 1.508× | 1.479× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 26/36 | 0.9806× | 0.9946× |
| jsonc | 28/36 | 0.9711× | 1.0035× |
| tsdoc | 32/36 | 0.9797× | 1.0032× |
| date-fns | 35/36 | 0.9755× | 1.0040× |
| locales | 34/36 | 0.9871× | 1.0057× |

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
| jsonc | native | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 6.0 |
| jsonc | simd128 | 4.0 | 1.0 | 5.0 | 6.0 |
| tsdoc | native | 6.0 | 1.0 | 7.0 | 11.0 |
| tsdoc | npm | 8.0 | 2.0 | 10.0 | 17.0 |
| tsdoc | simd128 | 7.0 | 2.0 | 9.0 | 17.0 |
| date-fns | native | 21.0 | 5.0 | 26.0 | 24.0 |
| date-fns | npm | 33.0 | 8.0 | 41.0 | 40.0 |
| date-fns | simd128 | 31.0 | 8.0 | 39.0 | 40.0 |
| locales | native | 31.0 | 8.0 | 39.0 | 69.0 |
| locales | npm | 51.0 | 12.0 | 63.0 | 115.0 |
| locales | simd128 | 49.0 | 12.0 | 61.0 | 115.0 |
