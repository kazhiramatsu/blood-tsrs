# tsrs 7.1.0 performance with wasm2blood

[Build and run the checker](README.md) · [Latest KPIs](https://github.com/kazhiramatsu/blood-tsrs/blob/kpi/KPI.md) · [History](https://github.com/kazhiramatsu/blood-tsrs/blob/kpi/history.tsv) · [Repeat the comparison](#repeating-the-comparison)

## Wasmer and Wasmtime results

The [first four-way run](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53110367464) used [blood-tsrs 60562cb](https://github.com/kazhiramatsu/blood-tsrs/tree/60562cbaef4a737bf963106b7857c75f7c567bb7), Wasmer 7.6.0 with LLVM and Wasmtime 52.0.1. The [ARM64 runner](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53110367464/job/164462714551) used a Neoverse N2 and the [x64 runner](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53110367464/job/164462714017) used an AMD EPYC 7763. Each ran all four commands in every order on one logical CPU. See the [build and timing procedure](#comparing-wasmer-and-wasmtime).

### Elapsed time by input

Median milliseconds over 24 runs with the default preset. Each check starts a fresh process. The `--version` rows measure a separate invocation with no project files.

| CPU | Input | Native tsrs | blood-tsrs | Wasmer LLVM | Wasmtime |
|---|---|---:|---:|---:|---:|
| ARM64 | `--version` | 2.416 | 3.546 | 25.207 | 3.609 |
| ARM64 | jsonc-parser | 11.011 | 15.234 | 38.760 | 19.379 |
| ARM64 | TSDoc | 21.774 | 31.363 | 59.772 | 41.909 |
| ARM64 | date-fns | 55.658 | 87.223 | 123.522 | 118.394 |
| ARM64 | date-fns locales | 112.709 | 183.983 | 237.048 | 249.450 |
| x64 | `--version` | 3.520 | 6.052 | 33.838 | 5.025 |
| x64 | jsonc-parser | 15.993 | 23.294 | 53.098 | 29.540 |
| x64 | TSDoc | 28.469 | 44.530 | 83.114 | 67.229 |
| x64 | date-fns | 71.658 | 115.879 | 167.823 | 164.531 |
| x64 | date-fns locales | 139.288 | 239.452 | 316.666 | 341.520 |

The native release had the lowest median for every project. Among the Wasm hosts, blood-tsrs had the lowest median on each project. The relative gap with Wasmer was largest on jsonc-parser, the smallest input. On ARM64, Wasmer took 25.207 ms just to report the version and 38.760 ms to check jsonc-parser. On x64, Wasmtime had the shortest `--version` time among the Wasm hosts.

### Elapsed time and peak memory across inputs

Each column divides blood-tsrs by the named runtime in the same mode. These are geometric means of the four per-entry ratios of medians. A value of 0.580× means blood-tsrs took 58% as long. Peak memory is the process peak RSS. The [README](README.md#native-tsrs-wasmer-and-wasmtime) gives the absolute time and memory for date-fns.

| CPU | Mode | Time / Wasmer | Time / Wasmtime | Peak RSS / Wasmer | Peak RSS / Wasmtime |
|---|---|---:|---:|---:|---:|
| ARM64 | Full check | 0.580× | 0.752× | 0.520× | 0.838× |
| ARM64 | `TSRS_FAST=1` | 0.582× | 0.756× | 0.508× | 0.827× |
| ARM64 | `--noCheck` | 0.448× | 0.760× | 0.479× | 0.838× |
| x64 | Full check | 0.592× | 0.713× | 0.515× | 0.768× |
| x64 | `TSRS_FAST=1` | 0.589× | 0.726× | 0.501× | 0.763× |
| x64 | `--noCheck` | 0.513× | 0.803× | 0.491× | 0.810× |

### Inside a date-fns check

Separate `--diagnostics` runs give the following median milliseconds for the default preset. Parse and bind times are added within each process before taking the median. These values come from tsrs's internal timers. They omit some costs that appear in the elapsed times above.

| Checker | ARM64 parse + bind | ARM64 check | x64 parse + bind | x64 check |
|---|---:|---:|---:|---:|
| Native tsrs | 26.0 | 24.0 | 35.0 | 31.0 |
| blood-tsrs | 40.0 | 39.0 | 58.0 | 49.0 |
| Wasmer 7.6.0 (LLVM) | 49.0 | 44.0 | 67.0 | 66.0 |
| Wasmtime 52.0.1 | 57.0 | 55.0 | 79.0 | 77.0 |

On both CPUs the differences extend into parsing, binding and type checking. These results include the effects of each compiler, runtime, host and build profile. They do not isolate the cost of linear memory or any one optimization.

### Repeat on main

[Run 53112194586](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53112194586) repeated the comparison as part of the full KPI suite. The [ARM64 runner](https://github.com/kazhiramatsu/blood-tsrs/blob/e8cc4339460e3068040f61fe71f15ce9d5456ba4/ARM64/runner.txt) again used a Neoverse N2. The [x64 runner](https://github.com/kazhiramatsu/blood-tsrs/blob/e8cc4339460e3068040f61fe71f15ce9d5456ba4/X64/runner.txt) used an AMD EPYC 9V45. The CPU changed between the two x64 runs, so compare the commands within each run.

The following figures are geometric means of the four project medians for full checks, with `--version` excluded. The time ratios use the native command from these same 24 rounds. The separate 36-round native and SIMD comparison in the [combined report](https://github.com/kazhiramatsu/blood-tsrs/blob/e8cc4339460e3068040f61fe71f15ce9d5456ba4/KPI.md) has its own native baseline.

| Checker | ARM64 ms | Time / native | ARM64 peak MB | x64 ms | Time / native | x64 peak MB |
|---|---:|---:|---:|---:|---:|---:|
| Native tsrs | 35.413 | 1.000× | 31.90 | 33.628 | 1.000× | 34.03 |
| blood-tsrs | 53.874 | 1.521× | 34.47 | 49.076 | 1.459× | 36.66 |
| Wasmer 7.6.0 (LLVM) | 92.126 | 2.602× | 66.40 | 80.829 | 2.404× | 70.97 |
| Wasmtime 52.0.1 | 71.255 | 2.012× | 40.87 | 61.862 | 1.840× | 45.41 |

On ARM64, blood-tsrs took 58.5% of Wasmer's time and 75.6% of Wasmtime's time. On x64 those figures were 60.7% and 79.3%. The [ARM64 measurements](https://github.com/kazhiramatsu/blood-tsrs/blob/e8cc4339460e3068040f61fe71f15ce9d5456ba4/ARM64/runtimes/summary.md) and [x64 measurements](https://github.com/kazhiramatsu/blood-tsrs/blob/e8cc4339460e3068040f61fe71f15ce9d5456ba4/X64/runtimes/summary.md) include all projects and phase timings. The [history](https://github.com/kazhiramatsu/blood-tsrs/blob/e8cc4339460e3068040f61fe71f15ce9d5456ba4/history.tsv) records 28 ratios per CPU, including the fast preset and `--noCheck`.

## Translating the published Wasm

The [pinned converter](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/converter/lower.blood#L757-L805) keeps the most recent expression in an accumulator while reading Wasm. This saves work during the translation step of `./blood-tsrs convert` and `./blood-tsrs build`. The generated files matched byte for byte in both comparisons, so the checker runs the same Blood code.

The [first run](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53130061214) and [repeat](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53131291870) each translated `@tsrs/wasm@7.1.0` 36 times per converter on one logical CPU with `-j 1`, alternating the order. The baseline was [2bf1774](https://github.com/kazhiramatsu/wasm2blood/tree/2bf1774). Times are medians for the translator alone. Download, compiler setup, Blood compilation and PGO training are excluded.

| Run | CPU | Before → after (ms) | Million instructions | Peak RSS before → after (MB) |
|---|---|---:|---:|---:|
| First | Neoverse N2 | 207.61 → 199.11 | 1,807.46 → 1,740.80 | 22.102 → 22.102 |
| First | Xeon 6975P-C | 190.77 → 186.22 | 1,933.73 → 1,855.61 | 22.882 → 22.886 |
| Repeat | Neoverse N2 | 208.39 → 200.14 | 1,807.46 → 1,740.80 | 22.102 → 22.102 |
| Repeat | EPYC 7763 | 249.91 → 241.10 | 1,933.73 → 1,855.61 | 22.757 → 22.762 |

ARM64 counts retired user instructions. x64 uses separate Cachegrind runs. Other [code generation experiments](https://github.com/kazhiramatsu/blood-tsrs/blob/03eebf16480d348aa706e0221584e0964bc70dcd/EXPERIMENTS.md) changed the output. One trial removed 2,368 copies. Another reused 150 integer loads. Neither improved TypeScript checking consistently. Those passes remain experimental.

## First standalone run

[Run 52947980158](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52947980158) used [blood-tsrs 91c00ad](https://github.com/kazhiramatsu/blood-tsrs/tree/91c00ad94fd19e64eb3f67f3ef0e0d45c192b228) and [wasm2blood 9fc04f7](https://github.com/kazhiramatsu/wasm2blood/tree/9fc04f73acc50e428518a5707ed96e6eab242051). The [ARM64 job](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52947980158/job/163936578802) ran on a Neoverse N2. The [x64 job](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52947980158/job/163936578757) ran on an AMD EPYC 7763. The [combined report](https://github.com/kazhiramatsu/blood-tsrs/blob/d4697a389526fdc7d745089882addb4f30f32ed4/KPI.md) links to the individual samples for both CPUs.

| Geometric mean over four entry points on one logical CPU | ARM64 | x64 |
|---|---:|---:|
| blood-tsrs npm time / published native | 1.535× | 1.598× |
| blood-tsrs npm time / Cargo release | 1.348× | 1.255× |
| blood-tsrs npm peak RSS / published native | 1.082× | 1.081× |
| SIMD time / npm time | 1.001× | 0.994× |
| SIMD instructions / npm instructions | 0.980× | 0.974× |

Each time ratio compares medians from the same 36-round group. One group contains published native, npm and SIMD. A separate group contains published native, Cargo release and npm. The instruction comparison uses retired user instructions on ARM64 and separate Cachegrind runs on x64. The SIMD builds executed fewer instructions on average, with little change in elapsed time.

Peak memory varied by project. For date-fns, the native and npm executables used 43.39 and 39.17 MB on ARM64, and 45.85 and 41.08 MB on x64. The smaller inputs raised the four-entry average. With `TSRS_FAST=1`, four workers processed a balanced batch 2.352× as fast as one on ARM64 and 1.686× as fast on x64. With differently sized requests the speedups were 1.597× and 1.371×.

## Earlier measurements in wasm2blood

The original experiments below used their own builds and runners. For example, the x64 comparison used an Intel Xeon. A difference between runs can reflect the machine, compiler, profile or host. Use within-run comparisons to evaluate a change.

### One check on one logical CPU

The [original December 2026 comparison](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52925214186) used Linux ARM64 (Neoverse N2) and x64 (Xeon 6975P-C), Blood 0.0.28 and the published native Linux tsrs 7.1.0. The [input definitions](https://github.com/kazhiramatsu/wasm2blood/blob/495333e/harness/blood/tsrs_fixtures.blood) pin the source revisions and flags. Two entry points come from the same date-fns tree. The main sample focuses on implementation files and excludes the earlier declaration-heavy Effect workload.

| Source | Entry point | Project files | ARM64 native / npm / SIMD (ms) | x64 native / npm / SIMD (ms) |
|---|---|---:|---:|---:|
| [jsonc-parser 3.3.1](https://github.com/microsoft/node-jsonc-parser/tree/3c9b4203d663061d87d4d34dd0004690aef94db5) | `src/main.ts` | 6 | 11.881 / 16.277 / 16.055 | 8.660 / 11.967 / 11.738 |
| [TSDoc 0.16.0](https://github.com/microsoft/tsdoc/tree/b6cf4d23d01bc4536985007a36eea9ba63972e01) | `tsdoc/src/index.ts` | 58 | 22.830 / 33.100 / 32.462 | 16.490 / 23.584 / 23.956 |
| [date-fns 4.1.0](https://github.com/date-fns/date-fns/tree/313b902b9a72c64501074db9bc2b9897d2db5140) | `src/index.ts` | 308 | 58.251 / 90.470 / 87.617 | 41.324 / 62.103 / 60.479 |
| date-fns locales | `src/locale/index.ts` | 542 | 116.832 / 188.763 / 184.931 | 85.958 / 137.236 / 135.831 |

Both Wasm columns use wasm2blood. The official Node.js wrapper runs in a separate, unpinned comparison in the linked CI run. Each cell reports medians over 36 rounds, rotating through all six orders. Each process starts fresh with warm file caches. Elapsed time includes startup, file access and exit. It excludes translation, compilation and PGO training. Native uses `--singleThreaded` and `RAYON_NUM_THREADS=1`. Blood uses `BLOOD_THREADS=1`. All processes share affinity to one logical CPU. All three use the default tsrs preset.

We checked file lists, diagnostics and exit status separately. Each timed check used `--noEmit --strict --incremental false --pretty false --target ES2022 --module ESNext --moduleResolution bundler --skipLibCheck true`. The library was `ES2022` for the first two entries and `ES2022,ESNext.Intl,DOM` for date-fns.

| Geometric mean of per-entry median time ratios | ARM64 | x64 |
|---|---:|---:|
| npm / native | 1.494 | 1.476 |
| SIMD / native | 1.462 | 1.461 |
| npm / native with `--noCheck` | 1.416 | 1.474 |
| SIMD / native with `--noCheck` | 1.373 | 1.411 |

`--version` is excluded from the means. `--noCheck` still includes file resolution, parsing, binding and global diagnostics. Separate `--diagnostics` runs on ARM64 put date-fns parse plus bind at 28 / 42 / 40 ms and checking at 25 / 41 / 40 ms, in the same order as above. On x64 these were 21 / 32 / 31 ms and 18 / 27 / 27 ms. Both stages contribute to the gap.

On date-fns, median peak RSS was 43.19 / 38.99 / 38.98 MB on ARM64 and 45.90 / 41.02 / 41.01 MB on x64. For the smaller jsonc-parser input, the native process used less memory on both CPUs.

### Fast preset and independent checks

The [same run](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52925214186) checked both settings for 24 rounds. With the published Wasm, `TSRS_FAST=1` and the tsrs flag `--fast` produced matching diagnostic counters. `--fast false` overrode the environment. For example, date-fns reported 43,768 symbols in normal mode and 22,906 in fast mode on ARM64. The preset changes checker behavior. The converter's separate `--fast` bump allocator stays disabled.

| Single check, four-entry geometric mean | ARM64 | x64 |
|---|---:|---:|
| Native fast / native normal | 1.014 | 0.991 |
| wasm2blood fast / wasm2blood normal | 1.017 | 1.023 |
| wasm2blood fast / native fast | 1.488 | 1.523 |

Fast mode helped the large locales entry by 2.0% on ARM64 and 2.7% on x64 through wasm2blood. The smaller inputs took longer and raised the overall average.

For parallel work, we ran four independent checks on the date-fns locale entry points `de`, `en-US`, `fr` and `ja` with `TSRS_FAST=1`. The table gives medians of 24 batches including startup. Native ran one single-threaded CLI process per check. The Blood pool schedules separate requests. One project still runs on one worker.

| CPU | Blood 1 / 2 / 4 workers (ms) | Speedup at 4 | Blood peak RSS 1 → 4 (MB) | Native at 4 (ms) |
|---|---:|---:|---:|---:|
| ARM64 | 118.984 / 64.539 / 49.449 | 2.406× | 29.15 → 56.32 | 39.262 |
| x64 | 97.289 / 69.014 / 55.192 | 1.763× | 31.32 → 57.70 | 42.047 |

In a batch with the four differently sized inputs from the first table, four workers gave 1.575× on ARM64 and 1.350× on x64. The largest request limits how soon the batch can finish.

### Which changes helped

Each row compares the new condition with its own control in the same job. The numbers are elapsed time ratios, so smaller is better. Runner CPUs and baselines varied. The rows overlap and should be read separately.

| Comparison | ARM64 | x64 |
|---|---:|---:|
| [SIMD initialization, PGO and ThinLTO together vs initial release build](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52913690264) | 0.739 | 0.798 |
| [Copy suitable data segments from string literals](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52912911724) | 0.971 | 0.960 |
| [Reuse open parent directories](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52915557479) | 0.975 | 0.979 |
| [Use the same Blood service providers for training and workers](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52917014433) | 0.978 | 0.980 |
| [Release and refill the directory cache at 128 handles](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52918691582) | 0.964 | 0.964 |

[Decoding packed data in 12-byte chunks](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52900613663) reduced `--version` time from 9.685 to 4.251 ms on ARM64 and from 7.723 to 4.098 ms on x64. Instruction counts fell from 108.83 to 13.79 million and from 110.48 to 14.57 million respectively. This initialization runs in the host and also benefits modules built without Wasm SIMD.

tsrs already uses an [arena](https://github.com/oxc-project/tsrs/blob/v7.1.0/crates/tsrs_core/src/arena.rs) for nodes and symbols. In an [earlier declaration-heavy sample](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52904955527), adding a second bump allocator reduced instructions by 2–3% but raised peak RSS by about 29–38%. Time ratios were 1.011 on ARM64 and 1.023 on x64. The build uses `--keep-malloc`.

### Rust and Wasm options

| Change to the input, full checks | ARM64 | x64 |
|---|---:|---:|
| [Rust `opt-level=3` vs `s`, Binaryen `-Os`](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52918863770) | 1.006 | 0.982 |
| [Binaryen `-O3` vs `-Os`, Rust `3`](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52918863770) | 1.011 | 1.002 |
| [Strip only vs Binaryen `-Os`, Rust `3`](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52918863770) | 1.007 | 1.007 |
| [Add `+simd128` to Rust `3` and Binaryen `-O3`](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52919885414) | 0.954 | 0.976 |
| [Add `+simd128` to Rust `s` and Binaryen `-Os`](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52925214186) | 0.979 | 0.990 |
| [Specialize 51 indirect calls in the published Wasm using a profile and guards](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52921631710) | 0.982 | 1.012 |

Rust `3` grew the `-Os` module from 10,201,598 to 13,189,078 bytes. With `--noCheck` it took 1.026× and 1.018× as long as Rust `s`. The optional SIMD build keeps the release size settings. It reduced instructions on all four entries on both CPUs. On date-fns the change was 500.48 → 487.19 million retired user instructions on ARM64 and 556.61 → 538.08 million instructions in separate Cachegrind runs on x64. TSDoc took 1.6% longer on x64 despite fewer instructions. With `--noCheck` the SIMD time ratios averaged 0.969 and 0.958.

The guarded calls barely changed date-fns instruction counts (500.35 → 500.49 million on ARM64 and 555.95 → 554.71 million on x64). The same rewrite gave a [0.997 time ratio in Wasmtime AOT](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52923315183) on ARM64. We left the rewrite out of the converter.

### Comparing two hosts for the same Wasm

In an [earlier ARM64 run](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52915879148), both hosts compiled the published module before timing. Wasmtime 52.0.1 AOT took 2.091× the published native time and wasm2blood took 1.601×. With `--noCheck` the ratios were 2.024 and 1.587. The Wasmtime host, file access, WASI and profile training differed. This comparison measures the two complete programs. It cannot separate Rust code generation from the cost of either host.

### Where the native advantage remains

The [published Linux build](https://github.com/oxc-project/tsrs/blob/v7.1.0/.github/workflows/release.yml#L130-L134) uses PGO and BOLT. In a [three-way ARM64 comparison](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52917974707), an ordinary Cargo release build from the same revision took 1.148× the published native time. wasm2blood took 1.244× the Cargo release time. Matching that control would require reducing the elapsed time of the translated program by 19.6% (1 − 1/1.244). That comparison includes other build differences and does not isolate either tool.

[Hardware counters on a Neoverse V3](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52923315183/job/163855405959) give another view of date-fns. Each value is a median of six user-mode measurements on one logical CPU, in millions. The events were measured in separate passes.

| Event | Published native | Cargo release | wasm2blood |
|---|---:|---:|---:|
| Instructions | 276.34 | 336.48 | 500.39 |
| L1 instruction cache misses | 4.10 | 7.01 | 8.41 |
| L1 data read misses | 1.18 | 1.13 | 1.14 |
| Front-end stall cycles | 22.69 | 36.72 | 37.92 |

The two release builds differ substantially in instruction delivery. The translated program executes about 164 million more instructions than ordinary Cargo release while their front-end stalls are close. The counters alone cannot assign the extra instructions to linear memory, the Rust compiler or the Blood backend.

The [lowering pass](https://github.com/kazhiramatsu/wasm2blood/blob/9fc04f7/converter/lower.blood) already converts the Wasm operand stack into expressions and temporaries. Linear memory remains visible. For example, in the ARM64 build above, [function 2157](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52910904665) maps to `tsrs_binder::Binder::declare_symbol_ex`. These instructions check the incoming memory view in its prologue, with intervening register saves omitted.

```asm
mov  x8, #0x1000000
movk x8, #0x1, lsl #32
cmp  x1, x8
b.ne 0x6bbc6c
```

[`own`](https://github.com/kazhiramatsu/wasm2blood/blob/9fc04f7/runtime/memory.blood) checks the fixed view length `0x101000000`. The [32-bit reservation](https://github.com/kazhiramatsu/wasm2blood/blob/9fc04f7/runtime/memory32.blood) allows the compiler to eliminate many individual slice checks. The converter's `--strict` mode also checks the currently accessible pages. Replacing guest addresses with host pointers would require preserving aliasing, `memory.grow` and the applicable trap behavior. One future experiment could promote a temporary only after proving its address cannot escape and all accesses are accounted for. These measurements do not establish how much that would save.

## Standalone build verification

At [blood-tsrs b1753ec](https://github.com/kazhiramatsu/blood-tsrs/tree/b1753ec6ca2d91a4ccca1677ae3014af9d37d17d), [npm](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53090058461), [source](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53090061083) and [simd128](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53090063418) each passed on Linux x64, Linux ARM64 and macOS ARM64. All nine jobs ran `blood-tsrs convert`, `build` and the [CLI examples](README.md#examples) with `CI`, `GITHUB_ACTIONS`, `RUNNER_TEMP` and the GitHub repository identifiers unset. A modified input failed the digest check. Restoring the original input produced a working checker. Each job verified the executable, an ordered batch and the TS2322 exit status without uploading the build.

### Earlier Linux builds

At [blood-tsrs 338a455](https://github.com/kazhiramatsu/blood-tsrs/tree/338a455d511d592923df63b629881575095f08c8), all six Linux builds passed their checksum and execution checks. Each job exercised the fast flag and an ordered batch with a TS2322 diagnostic and exit status 2. The links below record those historical checks. Use the [local build steps](README.md#quick-start) to generate your own executable.

| GitHub Actions build | Input Wasm SHA-256 | ARM64 executable | x64 executable |
|---|---|---|---|
| [npm](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52947530810) | `7fe978aa6c8a` | [`acc4aa9fb07c`](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52947530810/job/163930787959) | [`55577cfe5ae3`](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52947530810/job/163930787987) |
| [source](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52946931688) | `7fe978aa6c8a` | [`2c4b86f5c34b`](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52946931688/job/163928233820) | [`75a546d3dbb5`](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52946931688/job/163928233739) |
| [simd128](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52946931813) | `16b2ec4e1797` | [`05fbe89fc232`](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52946931813/job/163927663282) | [`ce3c29be6fa8`](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52946931813/job/163927663277) |

The table shows SHA-256 prefixes. A single Linux x64 job prepared the source Wasm for both CPUs, matching the full digest of the npm input. The npm and source executables had different digests on each CPU.

## Repeating the comparison

### Comparing Wasmer and Wasmtime

The [runtime comparison](harness/blood/runtime_bench.blood) runs four complete commands on one Linux logical CPU. Each uses tsrs 7.1.0. The three Wasm hosts start from the same `@tsrs/wasm` input with SHA-256 `7fe978aa6c8af729e6cf65372693ae385daffd872d0351d13fd0c130f611149f`.

| Command | Preparation on the measuring runner | Each timed process |
|---|---|---|
| Native tsrs | Verify the published Linux package | Run the release CLI with `--singleThreaded` and `RAYON_NUM_THREADS=1` |
| blood-tsrs | Translate with wasm2blood, then compile with ThinLTO and profile training | Start the [Blood host](host/app/main.blood) with `BLOOD_THREADS=1` |
| Wasmer 7.6.0 | Compile with `wasmer compile --llvm` | [Load the compiled module](harness/programs/wasmer.cpp) through the Wasmer C API |
| Wasmtime 52.0.1 | Compile and serialize with the Wasmtime C API | [Load the serialized module](harness/programs/wasmtime.cpp) through the same C API |

The [build steps](harness/blood/runtimes.blood) verify the [runtime archives](harness/runtimes.txt) and record the archive, adapter and compiled module hashes in `runner.txt`. The two C++ adapters share a [read-only implementation](harness/programs/tsrs_host.h) of the `tsrs_host.fs` and `fs_take` imports. Both use the runtime's own WASI implementation and call `_initialize`, `tsrs_input` and `tsrs_run`. The Blood host uses its own directory cache. These differences and the build profiles affect the comparison.

For each of [four entry points](harness/blood/fixtures.blood), the harness runs all 24 orders of the four commands with warm file caches. Each sample includes process creation, module loading, initialization, file access and exit. Compilation and training finish before timing. The separate `--version` row shows the cost of a short invocation. It has zero weight in the geometric means. No startup time is subtracted from the project measurements.

The three suites select `TSRS_FAST=0`, `TSRS_FAST=1` and `TSRS_FAST=0 --noCheck` respectively. For each suite, the harness checks version output, diagnostics and exit status against native tsrs and compares the full file list before timing each project. In separate processes it also compares compiler counters with explicit `--fast` and `--fast false` overrides. The `--noCheck` measurements still include loading, parsing, binding and other work. For phase timings, see the separate `--diagnostics` samples in `phases.tsv`.

### Run the current benchmarks

Open [KPI](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/kpi.yml) and select **Run workflow** on `main`. Enable `runtimes_only` to run `./blood-tsrs measure --runtimes-only` and download just the three four-way comparisons. This skips the SIMD and Cargo builds and leaves the published history unchanged. Leave the option off for the full run.

A push to `main` starts a full run when it changes the host, CLI, harness, build workflow or KPI workflow. The separate [CI workflow](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/check.yml) runs the smaller tests on pushes and pull requests. Its manual run also exercises the two runtime adapters on the published module with `./blood-tsrs runtimes`.

In a full run, each CPU job builds both variants from its own checkout with `./blood-tsrs build` and `./blood-tsrs build --simd128`. The harness checks the executable hashes, build identities and Wasm digests on that same runner, then fetches the pinned native packages and source trees. It builds a second native CLI from the same upstream revision with Cargo release settings. All compilation and PGO training finish before measurement.

The published npm Wasm stays identical on all CPUs. In [source](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53089598437) and [SIMD](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53089600943) rebuilds, Rust produced different bytes on Linux x64, Linux ARM64 and macOS ARM64 before Binaryen ran. Each build now checks the [digest for its host](README.md#build-options). Compare the SHA-256 values in `runner.txt` when comparing runs. In particular, the current ARM64 SIMD comparison includes a change of build host relative to the published Wasm. The earlier ARM64 run used a SIMD module prepared on x64.

| Suite | Processes per round | Rounds | Additional data |
|---|---|---:|---|
| `single` and `frontend` | Published native, blood-tsrs npm and SIMD on one CPU | 36 | `phases.tsv` for parse, bind and check times |
| `cargo-single` and `cargo-frontend` | Published native, Cargo release and blood-tsrs npm on one CPU | 36 | Identical native standard libraries |
| `fast` | Normal and fast for two engines, first unpinned native and Node, then pinned native and blood-tsrs | 24 | `presets.tsv` for environment and CLI overrides |
| `parallel` | One, two and four workers for blood-tsrs and the native scheduler | 24 | `workers.tsv` for request order, worker IDs and exit status |
| `runtimes`, `runtimes-fast` and `runtimes-frontend` | Native tsrs, blood-tsrs, Wasmer LLVM and Wasmtime on one CPU | 24 | `phases.tsv` for all three and `presets.tsv` for the fast preset |

The frontend suites pass `--noCheck`. A semantic error must disappear, while a syntax error still produces TS1109. All suites check file lists with `--listFiles` and test TS2322 separately. For the parallel comparison, each native worker runs a fresh process. Its peak RSS is the highest per-process peak reported by `wait4`. Concurrent native memory use can be higher.

Download the `kpi-ARM64` and `kpi-X64` artifacts. Each suite contains `summary.md` and `times.tsv`. The timing helper records elapsed time and peak RSS, plus retired user instructions when available. The x64 SIMD comparison counts instructions in separate Cachegrind runs. The `files-ARM64` and `files-X64` artifacts contain the verified input lists.

Only complete results from the same commit on both architectures enter `KPI.md` and `history.tsv` on the `kpi` branch. The ratios track changes over time. Diagnostic mismatches, missing measurements or inconsistent inputs fail the run. A ratio above one is valid data. Compare the CPU models in `runner.txt` before drawing conclusions about different runs.

### Earlier measurements

The [historical workflow](https://github.com/kazhiramatsu/wasm2blood/blob/495333e/.github/workflows/tsrs.yml) and [measurement harness](https://github.com/kazhiramatsu/wasm2blood/tree/495333e/harness/blood) record the benchmark commands and validation. The [build workflow](.github/workflows/build.yml) verifies the local conversion and checks the CLI independently of the KPI run. For a future Rust or LLVM comparison, keep the tsrs revision, input projects, allocator, PGO training set and Blood version fixed. Reproduce the published and SIMD hashes for the selected build host first. Record the new toolchain, target features, module size and hash separately, then compare the new and reference builds in the same CI job. Rotate the execution order and retain elapsed time, instructions and peak RSS alongside diagnostic and file-list checks. These numbers apply to this release and these inputs.
