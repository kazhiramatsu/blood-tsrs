## tsrs 7.1.0 on x64, 24 runs per setting

The -fast suffix means TSRS_FAST=1. All other timed processes set TSRS_FAST=0. Both use the original Wasm allocator. The translated program uses the published Wasm.

Each round starts four fresh processes in rotated order. A set of 24 rounds uses all permutations. Times include startup. File lists, diagnostics, TS2322 and exit status are verified separately. See presets.tsv for the explicit --fast and --fast false controls.

### Default native parallelism and official Node Wasm CLI, no CPU pinning

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs | 14.777 | 11.982 | 19.036 | 19.99 | 52.75 |
| jsonc | tsrs-fast | 14.021 | 12.554 | 16.978 | 19.96 | 59.28 |
| jsonc | node-wasm | 253.847 | 243.675 | 264.896 | 138.00 | 2703.77 |
| jsonc | node-wasm-fast | 254.428 | 247.319 | 266.985 | 139.61 | 2628.35 |
| tsdoc | tsrs | 20.199 | 16.240 | 25.029 | 30.70 | 122.53 |
| tsdoc | tsrs-fast | 21.188 | 17.824 | 23.749 | 31.81 | 128.53 |
| tsdoc | node-wasm | 342.859 | 335.565 | 361.726 | 168.16 | 4196.42 |
| tsdoc | node-wasm-fast | 338.775 | 331.815 | 353.423 | 167.70 | 4101.83 |
| date-fns | tsrs | 38.180 | 35.686 | 42.584 | 49.84 | 321.36 |
| date-fns | tsrs-fast | 39.272 | 35.229 | 45.163 | 52.76 | 378.82 |
| date-fns | node-wasm | 451.981 | 434.910 | 460.305 | 180.43 | 5994.35 |
| date-fns | node-wasm-fast | 446.176 | 436.676 | 458.167 | 176.18 | 5902.53 |
| locales | tsrs | 63.416 | 55.637 | 73.469 | 64.99 | 734.32 |
| locales | tsrs-fast | 62.774 | 53.802 | 68.425 | 68.48 | 782.72 |
| locales | node-wasm | 647.563 | 641.304 | 665.376 | 192.78 | 8671.80 |
| locales | node-wasm-fast | 640.609 | 630.935 | 665.229 | 188.19 | 8576.41 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs fast / normal | node-wasm fast / normal | node-wasm / tsrs normal | node-wasm / tsrs fast |
|---|---:|---:|---:|---:|
| jsonc | 0.949× | 1.002× | 17.179× | 18.146× |
| tsdoc | 1.049× | 0.988× | 16.974× | 15.989× |
| date-fns | 1.029× | 0.987× | 11.838× | 11.361× |
| locales | 0.990× | 0.989× | 10.211× | 10.205× |
| Geometric mean | 1.003× | 0.992× | 13.702× | 13.543× |

### One logical CPU (3), native --singleThreaded and RAYON_NUM_THREADS=1

| Project | Engine | Median ms | Min ms | Max ms | Median peak MB | Median M instructions |
|---|---|---:|---:|---:|---:|---:|
| jsonc | tsrs-1 | 9.204 | 8.023 | 11.883 | 17.43 | 47.78 |
| jsonc | tsrs-1-fast | 9.336 | 8.859 | 12.532 | 17.76 | 52.08 |
| jsonc | wasm2blood | 13.138 | 11.299 | 16.596 | 27.80 | 86.20 |
| jsonc | wasm2blood-fast | 14.248 | 12.333 | 17.822 | 27.63 | 94.84 |
| tsdoc | tsrs-1 | 16.578 | 15.793 | 23.301 | 28.76 | 108.44 |
| tsdoc | tsrs-1-fast | 16.853 | 16.244 | 22.725 | 29.04 | 112.30 |
| tsdoc | wasm2blood | 24.417 | 22.987 | 32.922 | 29.84 | 197.72 |
| tsdoc | wasm2blood-fast | 25.552 | 23.825 | 30.602 | 29.78 | 205.41 |
| date-fns | tsrs-1 | 40.306 | 39.412 | 52.752 | 46.11 | 298.59 |
| date-fns | tsrs-1-fast | 39.542 | 39.034 | 53.622 | 41.78 | 294.32 |
| date-fns | wasm2blood | 61.723 | 60.707 | 70.697 | 41.10 | 552.51 |
| date-fns | wasm2blood-fast | 61.465 | 59.876 | 71.176 | 37.20 | 555.70 |
| locales | tsrs-1 | 80.976 | 79.597 | 92.079 | 58.12 | 705.59 |
| locales | tsrs-1-fast | 80.239 | 77.788 | 96.115 | 55.89 | 679.34 |
| locales | wasm2blood | 132.936 | 131.490 | 140.631 | 52.62 | 1280.64 |
| locales | wasm2blood-fast | 129.608 | 128.096 | 141.632 | 48.53 | 1245.12 |

Elapsed time ratios. Lower is faster for the numerator.

| Project | tsrs-1 fast / normal | wasm2blood fast / normal | wasm2blood / tsrs-1 normal | wasm2blood / tsrs-1 fast |
|---|---:|---:|---:|---:|
| jsonc | 1.014× | 1.085× | 1.427× | 1.526× |
| tsdoc | 1.017× | 1.046× | 1.473× | 1.516× |
| date-fns | 0.981× | 0.996× | 1.531× | 1.554× |
| locales | 0.991× | 0.975× | 1.642× | 1.615× |
| Geometric mean | 1.001× | 1.025× | 1.516× | 1.553× |

Translated instructions in millions (Cachegrind in separate processes).

| Project | Normal | Fast | Fast / normal |
|---|---:|---:|---:|
| jsonc | 86.60 | 95.21 | 1.099× |
| tsdoc | 198.60 | 206.38 | 1.039× |
| date-fns | 554.84 | 557.91 | 1.006× |
| locales | 1286.10 | 1250.32 | 0.972× |

Separate --diagnostics runs. Median milliseconds.

| Project | Engine | Parse | Bind | Parse + bind | Check |
|---|---|---:|---:|---:|---:|
| jsonc | tsrs-1 | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | tsrs-1-fast | 3.0 | 1.0 | 4.0 | 3.0 |
| jsonc | wasm2blood | 3.5 | 1.0 | 5.0 | 4.0 |
| jsonc | wasm2blood-fast | 4.0 | 1.0 | 5.0 | 5.0 |
| tsdoc | tsrs-1 | 4.5 | 1.0 | 5.5 | 8.0 |
| tsdoc | tsrs-1-fast | 5.0 | 1.0 | 6.0 | 8.0 |
| tsdoc | wasm2blood | 7.0 | 2.0 | 9.0 | 12.0 |
| tsdoc | wasm2blood-fast | 6.0 | 2.0 | 8.0 | 12.0 |
| date-fns | tsrs-1 | 15.0 | 5.0 | 20.0 | 17.5 |
| date-fns | tsrs-1-fast | 16.0 | 3.0 | 19.0 | 17.5 |
| date-fns | wasm2blood | 24.0 | 6.0 | 30.0 | 27.0 |
| date-fns | wasm2blood-fast | 25.0 | 5.0 | 30.0 | 27.0 |
| locales | tsrs-1 | 23.5 | 7.0 | 31.0 | 50.0 |
| locales | tsrs-1-fast | 24.0 | 5.0 | 29.0 | 49.0 |
| locales | wasm2blood | 37.0 | 10.0 | 47.0 | 83.0 |
| locales | wasm2blood-fast | 37.0 | 8.0 | 45.0 | 81.0 |
