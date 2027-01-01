## --noCheck on x64, tsrs 7.1.0

All three commands share logical CPU 3. Each starts a fresh process with warm file caches. Native runs with --singleThreaded and RAYON_NUM_THREADS=1. Blood uses BLOOD_THREADS=1. TSRS_FAST is off.

The 36 rounds rotate through all six orders. Times include process startup, file access and exit. Startup alone runs --version and is excluded from the geometric mean. File lists, diagnostics and exit codes are checked separately.

Cargo release uses the upstream GNU CLI without PGO or BOLT. Both native commands use the same standard libraries.

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| startup | native | 1.922 | 1.782 | 2.926 | 8.38 | n/a |
| startup | cargo | 1.849 | 1.686 | 2.339 | 9.31 | n/a |
| startup | npm | 3.975 | 3.278 | 4.908 | 17.24 | n/a |
| jsonc | native | 8.802 | 7.140 | 10.519 | 16.03 | n/a |
| jsonc | cargo | 8.732 | 7.761 | 13.837 | 18.77 | n/a |
| jsonc | npm | 12.563 | 9.552 | 16.221 | 26.14 | n/a |
| tsdoc | native | 11.772 | 9.908 | 16.452 | 16.49 | n/a |
| tsdoc | cargo | 12.527 | 11.010 | 17.260 | 19.34 | n/a |
| tsdoc | npm | 17.372 | 14.689 | 22.954 | 28.28 | n/a |
| date-fns | native | 34.412 | 32.472 | 43.596 | 39.11 | n/a |
| date-fns | cargo | 38.745 | 36.633 | 47.956 | 36.24 | n/a |
| date-fns | npm | 51.022 | 47.631 | 65.829 | 37.97 | n/a |
| locales | native | 47.714 | 44.930 | 60.822 | 48.12 | n/a |
| locales | cargo | 54.450 | 50.748 | 59.531 | 41.70 | n/a |
| locales | npm | 72.356 | 69.513 | 81.085 | 44.45 | n/a |

Ratios of median elapsed times. Lower is faster for the numerator.

| Project | npm / cargo | cargo / native | npm / native |
|---|---:|---:|---:|
| startup | 2.150× | 0.962× | 2.068× |
| jsonc | 1.439× | 0.992× | 1.427× |
| tsdoc | 1.387× | 1.064× | 1.476× |
| date-fns | 1.317× | 1.126× | 1.483× |
| locales | 1.329× | 1.141× | 1.516× |
| Geometric mean | 1.367× | 1.079× | 1.475× |

Paired rounds for npm against cargo.

| Project | Faster rounds | Median paired ratio | Peak MB ratio |
|---|---:|---:|---:|
| startup | 0/36 | 2.0038× | 1.8505× |
| jsonc | 1/36 | 1.3795× | 1.3925× |
| tsdoc | 1/36 | 1.3198× | 1.4626× |
| date-fns | 0/36 | 1.3238× | 1.0479× |
| locales | 0/36 | 1.3302× | 1.0660× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | native | 4.0 | 1.0 | 5.5 | 0.0 |
| jsonc | cargo | 5.0 | 1.0 | 6.0 | 0.0 |
| jsonc | npm | 5.0 | 2.0 | 7.5 | 0.0 |
| tsdoc | native | 7.0 | 2.0 | 9.0 | 0.0 |
| tsdoc | cargo | 7.0 | 2.0 | 10.0 | 0.0 |
| tsdoc | npm | 11.0 | 3.0 | 14.0 | 0.0 |
| date-fns | native | 24.0 | 7.0 | 30.0 | 0.0 |
| date-fns | cargo | 26.0 | 9.0 | 35.0 | 0.0 |
| date-fns | npm | 36.5 | 9.0 | 46.0 | 0.0 |
| locales | native | 33.0 | 10.0 | 43.0 | 0.0 |
| locales | cargo | 38.0 | 12.0 | 50.0 | 0.0 |
| locales | npm | 52.0 | 14.0 | 66.0 | 0.0 |
