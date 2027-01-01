## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.117 | 1.838 | 2.293 | 7.38 | 1.04 |
| startup | npm | 3.329 | 3.039 | 3.518 | 15.16 | 3.99 |
| startup | simd128 | 3.279 | 3.054 | 3.449 | 15.34 | 4.00 |
| jsonc | native | 6.971 | 6.399 | 8.002 | 15.29 | 24.97 |
| jsonc | npm | 9.135 | 8.656 | 9.645 | 22.45 | 45.34 |
| jsonc | simd128 | 8.857 | 8.365 | 11.796 | 22.16 | 43.20 |
| tsdoc | native | 9.892 | 8.597 | 10.648 | 15.71 | 41.10 |
| tsdoc | npm | 13.575 | 12.995 | 14.248 | 25.53 | 74.25 |
| tsdoc | simd128 | 13.136 | 12.499 | 13.706 | 25.96 | 71.26 |
| date-fns | native | 29.602 | 26.768 | 30.496 | 36.61 | 159.68 |
| date-fns | npm | 45.009 | 43.961 | 46.387 | 35.70 | 288.96 |
| date-fns | simd128 | 43.393 | 42.568 | 44.595 | 35.79 | 276.64 |
| locales | native | 41.867 | 40.605 | 44.055 | 45.81 | 239.48 |
| locales | npm | 67.346 | 66.572 | 68.867 | 42.12 | 435.99 |
| locales | simd128 | 65.311 | 64.553 | 66.674 | 42.21 | 421.40 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.985× | 1.573× | 1.549× |
| jsonc | 0.969× | 1.310× | 1.270× |
| tsdoc | 0.968× | 1.372× | 1.328× |
| date-fns | 0.964× | 1.520× | 1.466× |
| locales | 0.970× | 1.609× | 1.560× |
| Geometric mean | 0.968× | 1.448× | 1.402× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 27/36 | 0.9846× | 1.0119× |
| jsonc | 30/36 | 0.9685× | 0.9867× |
| tsdoc | 35/36 | 0.9621× | 1.0167× |
| date-fns | 36/36 | 0.9633× | 1.0025× |
| locales | 36/36 | 0.9726× | 1.0021× |

Median retired user instructions, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 3.99 | 4.00 | 1.003× |
| jsonc | 45.34 | 43.20 | 0.953× |
| tsdoc | 74.25 | 71.26 | 0.960× |
| date-fns | 288.96 | 276.64 | 0.957× |
| locales | 435.99 | 421.40 | 0.967× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 3.0 | 1.0 | 4.0 | 0.0 |
| jsonc | npm | 4.0 | 1.0 | 5.0 | 0.0 |
| jsonc | simd128 | 4.0 | 1.0 | 5.0 | 0.0 |
| tsdoc | native | 5.0 | 1.0 | 6.0 | 0.0 |
| tsdoc | npm | 7.0 | 2.0 | 9.0 | 0.0 |
| tsdoc | simd128 | 7.0 | 2.0 | 9.0 | 0.0 |
| date-fns | native | 20.0 | 5.0 | 25.0 | 0.0 |
| date-fns | npm | 31.0 | 8.0 | 39.0 | 0.0 |
| date-fns | simd128 | 30.0 | 8.0 | 38.0 | 0.0 |
| locales | native | 29.0 | 7.0 | 36.0 | 0.0 |
| locales | npm | 49.0 | 12.0 | 61.0 | 0.0 |
| locales | simd128 | 47.0 | 12.0 | 59.0 | 0.0 |
