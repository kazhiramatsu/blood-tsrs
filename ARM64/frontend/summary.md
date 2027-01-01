## --noCheck on arm64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.354 | 1.996 | 2.929 | 7.38 | 1.04 |
| startup | npm | 3.540 | 3.211 | 3.907 | 15.29 | 3.99 |
| startup | simd128 | 3.467 | 3.184 | 3.825 | 15.21 | 4.00 |
| jsonc | native | 7.426 | 6.703 | 9.145 | 15.29 | 24.97 |
| jsonc | npm | 9.551 | 9.149 | 10.665 | 22.98 | 45.33 |
| jsonc | simd128 | 9.220 | 8.885 | 9.844 | 24.28 | 43.13 |
| tsdoc | native | 10.584 | 8.936 | 11.410 | 15.71 | 41.10 |
| tsdoc | npm | 14.281 | 13.831 | 15.016 | 25.54 | 74.24 |
| tsdoc | simd128 | 13.863 | 13.314 | 14.583 | 25.82 | 71.18 |
| date-fns | native | 31.398 | 28.236 | 33.233 | 36.61 | 159.68 |
| date-fns | npm | 46.681 | 45.275 | 47.917 | 35.63 | 288.90 |
| date-fns | simd128 | 45.050 | 44.193 | 46.420 | 35.66 | 276.31 |
| locales | native | 44.360 | 42.661 | 45.882 | 45.80 | 239.48 |
| locales | npm | 70.009 | 68.102 | 71.651 | 42.05 | 435.88 |
| locales | simd128 | 68.141 | 67.166 | 69.090 | 42.20 | 421.09 |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 0.980× | 1.504× | 1.473× |
| jsonc | 0.965× | 1.286× | 1.242× |
| tsdoc | 0.971× | 1.349× | 1.310× |
| date-fns | 0.965× | 1.487× | 1.435× |
| locales | 0.973× | 1.578× | 1.536× |
| Geometric mean | 0.969× | 1.421× | 1.376× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 26/36 | 0.9770× | 0.9946× |
| jsonc | 29/36 | 0.9678× | 1.0566× |
| tsdoc | 34/36 | 0.9612× | 1.0110× |
| date-fns | 35/36 | 0.9656× | 1.0007× |
| locales | 36/36 | 0.9727× | 1.0034× |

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
| date-fns | npm | 33.0 | 8.0 | 41.0 | 0.0 |
| date-fns | simd128 | 31.0 | 8.0 | 39.0 | 0.0 |
| locales | native | 31.0 | 8.0 | 39.0 | 0.0 |
| locales | npm | 51.0 | 12.0 | 63.0 | 0.0 |
| locales | simd128 | 49.0 | 12.0 | 61.0 | 0.0 |
