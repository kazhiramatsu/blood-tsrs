## Full check on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

npm and simd128 are the two Blood executables. Both use ThinLTO and training on the TypeScript declarations.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 2.558 | 2.044 | 3.288 | 8.37 | n/a |
| startup | npm | 4.441 | 3.681 | 5.493 | 17.65 | n/a |
| startup | simd128 | 4.834 | 3.774 | 5.694 | 17.90 | n/a |
| jsonc | native | 12.235 | 10.605 | 16.429 | 17.44 | n/a |
| jsonc | npm | 17.024 | 15.269 | 21.944 | 27.71 | n/a |
| jsonc | simd128 | 17.315 | 15.255 | 32.126 | 27.84 | n/a |
| tsdoc | native | 21.140 | 20.374 | 27.238 | 28.78 | n/a |
| tsdoc | npm | 31.890 | 31.089 | 37.071 | 30.18 | n/a |
| tsdoc | simd128 | 32.588 | 30.603 | 40.998 | 30.10 | n/a |
| date-fns | native | 55.108 | 51.285 | 65.418 | 46.01 | n/a |
| date-fns | npm | 85.588 | 83.355 | 118.228 | 41.20 | n/a |
| date-fns | simd128 | 83.644 | 81.340 | 90.898 | 41.23 | n/a |
| locales | native | 107.424 | 103.817 | 148.968 | 58.12 | n/a |
| locales | npm | 180.402 | 176.631 | 192.507 | 52.73 | n/a |
| locales | simd128 | 178.026 | 174.719 | 183.011 | 52.77 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | simd128 / npm | npm / native | simd128 / native |
|---|---:|---:|---:|
| startup | 1.088× | 1.736× | 1.889× |
| jsonc | 1.017× | 1.391× | 1.415× |
| tsdoc | 1.022× | 1.508× | 1.542× |
| date-fns | 0.977× | 1.553× | 1.518× |
| locales | 0.987× | 1.679× | 1.657× |
| Geometric mean | 1.001× | 1.530× | 1.531× |

Paired rounds for simd128 against npm.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 13/36 | 1.0602× | 1.0138× |
| jsonc | 19/36 | 0.9868× | 1.0048× |
| tsdoc | 19/36 | 0.9986× | 0.9973× |
| date-fns | 30/36 | 0.9743× | 1.0008× |
| locales | 32/36 | 0.9842× | 1.0007× |

Separate Cachegrind runs, measured outside the timing loop, in millions.

| Project | npm | simd128 | simd128 / npm |
|---|---:|---:|---:|
| startup | 4.10 | 4.11 | 1.003× |
| jsonc | 86.52 | 83.52 | 0.965× |
| tsdoc | 198.31 | 194.06 | 0.979× |
| date-fns | 551.27 | 532.78 | 0.966× |
| locales | 1280.16 | 1260.92 | 0.985× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.0 | 4.0 |
| jsonc | npm | 5.0 | 2.0 | 7.0 | 6.0 |
| jsonc | simd128 | 4.5 | 2.0 | 7.0 | 6.0 |
| tsdoc | native | 6.0 | 2.0 | 8.0 | 9.0 |
| tsdoc | npm | 8.0 | 3.0 | 11.0 | 15.0 |
| tsdoc | simd128 | 9.0 | 3.0 | 11.0 | 16.0 |
| date-fns | native | 22.0 | 7.0 | 29.0 | 22.0 |
| date-fns | npm | 33.0 | 10.0 | 43.0 | 35.0 |
| date-fns | simd128 | 31.0 | 10.0 | 41.0 | 35.0 |
| locales | native | 32.0 | 10.0 | 42.0 | 59.0 |
| locales | npm | 53.0 | 15.0 | 68.0 | 102.0 |
| locales | simd128 | 51.0 | 15.0 | 66.0 | 102.0 |
