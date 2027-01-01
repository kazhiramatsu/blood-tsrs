# blood-tsrs

[![CI](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/check.yml/badge.svg?branch=main)](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/check.yml) [![KPI](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/kpi.yml/badge.svg?branch=main)](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/kpi.yml) [![Verify local build](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/build.yml)

## What is blood-tsrs?

blood-tsrs lets you turn [tsrs 7.1.0](https://github.com/oxc-project/tsrs/tree/v7.1.0) into a native TypeScript checker on your own machine using [wasm2blood](https://github.com/kazhiramatsu/wasm2blood).

[Quick Start](#quick-start) · [Examples](#examples) · [Parallel checks](#parallel-checks-with-ordered-output) · [Performance](#performance) · [Limitations](#compatibility--limitations) · [CI and KPIs](#ci-and-kpis)

## Why blood-tsrs?

- **Build locally.** This repository provides the conversion steps and a read-only Blood host. The generated Blood files and executable stay in your checkout.
- **Inspect the conversion.** Stop after translation to explore the generated code, or compile it into a checker with the TypeScript standard library declarations built in.
- **Keep diagnostics in order.** Run independent checks in parallel and collect their output in request order.
- **Repeat the comparison.** The build pins the checker, converter and training data. The benchmarks verify diagnostics, exit codes and input files before timing each check.

## Quick Start

Use **macOS 15+ on Apple Silicon** or **Ubuntu 24.04 on x64 or ARM64**. The default build needs internet access to GitHub and the npm registry. It fetches the pinned Blood toolchain, converter and Wasm input automatically. You can leave Node.js, npm and Rust uninstalled.

### 1. Prepare the toolchain

On macOS, install the Xcode Command Line Tools with `xcode-select --install` if needed. On Ubuntu, run the following in the shell you will use for the build.

```sh
sudo apt-get update
sudo apt-get install -y git curl ca-certificates tar openssl libdigest-sha-perl \
  clang-18 lld-18 llvm-18 libclang-rt-18-dev
export PATH="/usr/lib/llvm-18/bin:$PATH"
```

### 2. Build the checker

```sh
git clone https://github.com/kazhiramatsu/blood-tsrs.git
cd blood-tsrs
./blood-tsrs build
./blood-tsrs --version
```

`build` verifies the upstream Wasm, translates it, trains the compiler profile and checks the resulting `target/tsrs`. The first build can take several minutes. The version includes `tsrs 7.1.0`.

**Only want to inspect the Blood code?** Run `./blood-tsrs convert` in the checkout. It stops after generating the workspace in `target/harness/npm/`. Start with `tsrs/lib.blood` and `tsrs/imports.blood` inside that directory. A full build also generates these files.

### 3. Run your first check

Add this checkout to your current shell's `PATH` and run `blood-tsrs` from the directory you want it to read.

```sh
export PATH="$PWD:$PATH"
demo=$(mktemp -d)
cd "$demo"
printf 'const n: number = 1\n' > ok.ts
blood-tsrs --noEmit --strict ok.ts
```

A successful check prints nothing and exits with status 0. Keep this shell open for the examples.

## Examples

### See a type error

```sh
printf 'const n: string = 1\n' > bad.ts
blood-tsrs --noEmit --strict --pretty false bad.ts
```

The checker reports `TS2322` for `bad.ts` and exits with status 2.

### Check an existing project

Pass an absolute directory to `run` to choose a project without changing directories. File names are relative to the project root.

```sh
blood-tsrs run /absolute/path/to/project --noEmit --strict src/main.ts
```

### Try the tsrs fast preset

```sh
TSRS_FAST=1 blood-tsrs --noEmit --strict ok.ts
blood-tsrs --fast --noEmit --strict ok.ts
```

These select the same tsrs preset. Use `--fast false` to override the environment. The preset changes compiler behavior and its effect on elapsed time [varies by project](BENCHMARKS.md#fast-preset-and-independent-checks).

## Parallel checks with ordered output

Run two independent checks in one process. Separate requests with `--blood-next` and include `--noEmit` in each one.

```sh
BLOOD_THREADS=2 blood-tsrs --blood-batch \
  --noEmit --strict ok.ts --blood-next --noEmit --pretty false bad.ts
```

The [worker pool](host/app/main.blood) can finish the checks in either order. It replays stdout and stderr in **request order** and returns the first nonzero status in that order. Here only `bad.ts` reports an error, so the batch exits with status 2. A single check always runs on one worker.

## Performance

[Latest KPIs](https://github.com/kazhiramatsu/blood-tsrs/blob/kpi/KPI.md) · [Run history](https://github.com/kazhiramatsu/blood-tsrs/blob/kpi/history.tsv) · [Method and earlier results](BENCHMARKS.md)

The [Wasm translation step](BENCHMARKS.md#translating-the-published-wasm) took 2.4–4.1% less time with the updated converter on one thread. It produced identical Blood files, so this saving applies only when building the checker.

### Native tsrs, Wasmer and Wasmtime

In the [first four-way comparison](BENCHMARKS.md#wasmer-and-wasmtime-results), **native tsrs was fastest**. **blood-tsrs was the fastest of the three Wasm hosts** on all four inputs on both the Neoverse N2 (ARM64) and the AMD EPYC 7763 (x64). The hosts compiled the same `@tsrs/wasm@7.1.0` module before timing.

For a full check of **date-fns** (308 project files), blood-tsrs used the least peak memory. Each cell is the median of 24 fresh processes on one logical CPU. Time includes startup, loading, file access and exit.

| Checker | ARM64 ms | ARM64 peak MB | x64 ms | x64 peak MB |
|---|---:|---:|---:|---:|
| Native tsrs | 55.658 | 43.39 | 71.658 | 45.84 |
| blood-tsrs | 87.223 | 39.10 | 115.879 | 41.02 |
| Wasmer 7.6.0 (LLVM) | 123.522 | 73.61 | 167.823 | 78.10 |
| Wasmtime 52.0.1 | 118.394 | 50.26 | 164.531 | 54.66 |

Across jsonc-parser, TSDoc, date-fns and date-fns locales, blood-tsrs took the following fraction of each runtime's elapsed time. Each ratio is the geometric mean of the four ratios of medians. Lower is better for blood-tsrs.

| Mode | ARM64 / Wasmer | ARM64 / Wasmtime | x64 / Wasmer | x64 / Wasmtime |
|---|---:|---:|---:|---:|
| Full check | 0.580× | 0.752× | 0.592× | 0.713× |
| `TSRS_FAST=1` | 0.582× | 0.756× | 0.589× | 0.726× |
| `--noCheck` | 0.448× | 0.760× | 0.513× | 0.803× |

On ARM64, `--version` alone took 3.55 ms in blood-tsrs, 25.21 ms in Wasmer and 3.61 ms in Wasmtime. See [all inputs, memory ratios and compiler phase timings](BENCHMARKS.md#wasmer-and-wasmtime-results) and the [measurement method](BENCHMARKS.md#comparing-wasmer-and-wasmtime).

A [second run](BENCHMARKS.md#repeat-on-main) used the same ARM64 model and an AMD EPYC 9V45 on x64. Native tsrs and blood-tsrs again placed first and second on every full check. On the 9V45, blood-tsrs took 60.7% of Wasmer's time and 79.3% of Wasmtime's. The [published report](https://github.com/kazhiramatsu/blood-tsrs/blob/e8cc4339460e3068040f61fe71f15ce9d5456ba4/KPI.md) links to every sample.

### Native builds and parallel checks

In the [first standalone run](BENCHMARKS.md#first-standalone-run), a single check took **1.535× the published native time on ARM64** and **1.598× on x64**. This earlier run used the same four entry points in separate groups of measurements. Each row below is the geometric mean of four per-entry ratios of medians on one logical CPU. Lower is better.

| Single check | ARM64 | x64 |
|---|---:|---:|
| Elapsed time / published native | 1.535× | 1.598× |
| Elapsed time / Cargo release | 1.348× | 1.255× |
| Peak RSS / published native | 1.082× | 1.081× |
| Elapsed time with `--noCheck` / native with `--noCheck` | 1.470× | 1.540× |
| Elapsed time with `TSRS_FAST=1` / default blood-tsrs | 1.019× | 1.007× |

For four independent date-fns locale checks with `TSRS_FAST=1`, four workers reduced elapsed time and raised peak memory.

| Batch of four checks | ARM64 | x64 |
|---|---:|---:|
| Elapsed time, 1 → 4 workers (ms) | 116.545 → 49.548 | 139.902 → 82.982 |
| Speedup with 4 workers | 2.35× | 1.69× |
| Peak RSS, 1 → 4 workers (MB) | 29.30 → 55.57 | 31.35 → 57.89 |

The runners used a Neoverse N2 and an AMD EPYC 7763. The [earlier measurements](BENCHMARKS.md#one-check-on-one-logical-cpu) include a different x64 CPU. Compare variants within the same run.

## Compatibility & Limitations

- The [host](host/imports.blood) targets `@tsrs/wasm@7.1.0`. Linux uses `/proc/self/fd` to cache open directories. macOS checks the path components on each lookup.
- Run from a trusted, stable directory. The command uses the current directory as the project root unless you use `run`. Parent traversal and symlinks below the root are rejected. Keep dependencies inside the root and leave the tree unchanged during checks.
- Use `--noEmit`. The host does not write JavaScript, declarations or incremental build files. Each request starts fresh.
- Parallelism applies to independent requests. A large request can determine the total duration of a batch.

## How it works

1. The [build script](harness/blood/tsrs_build.blood) verifies the Wasm input. The default comes from npm. Two optional builds compile pinned upstream Rust source for `wasm32-wasip1`.
2. [wasm2blood](https://github.com/kazhiramatsu/wasm2blood) translates the module with `--keep-malloc --fs-import tsrs_host:fs --host-state HostState`. The guest keeps its allocator. The host supplies file access to the selected import and its callers. The build installs [`imports.blood`](host/imports.blood) before translation and leaves the generated code unchanged.
3. Blood builds the [host and guest](harness/blood/tsrs.blood) with ThinLTO. Profile-guided optimization trains on `typescript@5.9.3/lib/typescript.d.ts`, separate from the measured projects.
4. The [application](host/app/main.blood) gives each instance its own [host state](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/docs/usage.md#host-state) before initialization. The state holds the project root, a pending reply and cached directory handles. After collecting diagnostics, the application recovers the state with `into_data` and closes the handles.

The upstream tsrs contributors maintain the checker. This host and its [first measurements](https://github.com/kazhiramatsu/wasm2blood/tree/9fc04f7/harness) started in wasm2blood, whose design draws on [@goccy’s wasm2go](https://github.com/goccy/wasm2go).

## Development & License

### Build options

Run these commands in the checkout. Each input has a separate directory under `target/harness/`. The last successful full build supplies `target/tsrs`. The command reuses it for checks and builds the default input on first use if the executable is missing. Run `./blood-tsrs build` again after changing the host or updating the checkout.

| Command | Input | Workspace |
|---|---|---|
| `./blood-tsrs build` | Published `@tsrs/wasm@7.1.0` | `npm/` |
| `./blood-tsrs build --from-source` | Pinned upstream Rust source | `source/` |
| `./blood-tsrs build --simd128` | Same source with `+simd128` | `simd128/` |

Use `convert` in place of `build` to stop after translation. Add `--wasm-only` to `build` to stop earlier at `target/harness/tsrs-input-<input>/tsrs.wasm`. Each full build records its settings and checksums in `BUILD.txt` and `SHA256SUMS` in that input's workspace. Regenerating the workspace replaces edits under `tsrs/`. Make host changes in [host/](host/) instead.

<details>
<summary>Rebuild the Wasm from upstream Rust source</summary>

The two source options require Git and rustup. The [build script](harness/blood/tsrs_wasm.blood) checks out [tsrs a65767f](https://github.com/oxc-project/tsrs/tree/a65767fabed748f84e7293abfa4c853a02f560be) under `target/harness/upstream/`. It follows the [upstream recipe](https://github.com/oxc-project/tsrs/blob/a65767fabed748f84e7293abfa4c853a02f560be/tools/wasm/build.sh) with Rust 1.100.1, `wasm32-wasip1`, `opt-level=s`, fat LTO, one codegen unit and Binaryen 133 `-Os`. The SIMD build adds `-C target-feature=+simd128`.

The published npm input has one SHA-256 on all platforms. When building from source, Rust produces different Wasm bytes on each build host, even before Binaryen runs. The [source](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53089598437) and [SIMD](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53089600943) checks reproduced these digests in separate checkouts.

| Input | Build host | Bytes | Wasm SHA-256 |
|---|---|---:|---|
| npm | All | 10,201,598 | `7fe978aa6c8af729e6cf65372693ae385daffd872d0351d13fd0c130f611149f` |
| source | Linux x64 | 10,201,598 | `7fe978aa6c8af729e6cf65372693ae385daffd872d0351d13fd0c130f611149f` |
| simd128 | Linux x64 | 10,170,886 | `16b2ec4e179774fdb269941290e7c9e32cfe4b7d2ea93fc2e10c8c5ea7eaadea` |
| source | Linux ARM64 | 10,202,545 | `a4143153eec5211b38fe37c01ceab9e1e3ded1fcc4b89a360635eb84e14e6efd` |
| simd128 | Linux ARM64 | 10,171,804 | `21843c6658a0a5517047348df3dd861320246ec63ab1aea4020981fffbe2395f` |
| source | macOS ARM64 | 10,203,487 | `045b1fc2c41e3d160fdb76582824514d92c670444a658ee6f58d7b42a0740f94` |
| simd128 | macOS ARM64 | 10,172,708 | `a917969257ab2f315ebb43f04f7cde8dffa5028c710e6e3d492be09ed7a04154` |

The [original verification](BENCHMARKS.md#standalone-build-verification) used a single Linux x64 job to prepare the input for both CPUs. Use the default npm input to translate the same bytes everywhere.

</details>

### CI and KPIs

| Workflow | When it runs | What it checks |
|---|---|---|
| [CI](.github/workflows/check.yml) | Pushes except to `kpi`, pull requests and manual runs | `./blood-tsrs check` runs lint and [host tests](harness/blood/tsrs_host_tests.blood) on Linux x64 and ARM64. Manual runs also check Wasmer and Wasmtime against native tsrs. |
| [Verify local build](.github/workflows/build.yml) | Manual, choose `npm`, `source` or `simd128` | Runs the [local commands](BENCHMARKS.md#standalone-build-verification) on both Linux architectures and Apple Silicon. |
| [KPI](.github/workflows/kpi.yml) | Changes on `main` to the host, CLI, harness, build workflow or KPI workflow, plus manual runs | Records [28 metrics per CPU](https://github.com/kazhiramatsu/blood-tsrs/blob/kpi/KPI.md) covering time, peak RSS, instructions, parallel checks and comparisons with Wasmer and Wasmtime. |

To repeat just the [four-way comparison](BENCHMARKS.md#comparing-wasmer-and-wasmtime), open [KPI](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/kpi.yml), select **Run workflow** and enable `runtimes_only`. Download `kpi-ARM64` and `kpi-X64` from the run. This option leaves the published KPIs unchanged.

The KPI job validates input hashes, file lists, diagnostics and exit codes. It updates the [history](https://github.com/kazhiramatsu/blood-tsrs/blob/kpi/history.tsv) only when both CPUs report a complete set for the same commit on `main`. Only text reports and lists of input files are uploaded. The Wasm, Blood output and executables stay on the temporary runners.

Use `./blood-tsrs lint` locally for type checking and linting. `./blood-tsrs setup` builds just the [pinned converter](https://github.com/kazhiramatsu/wasm2blood/tree/38b3da0/converter) into `target/wasm2blood`. The full test suite and measurements run in GitHub Actions.

### License

Upstream tsrs provides its [Apache License 2.0](https://github.com/oxc-project/tsrs/blob/v7.1.0/LICENSE) and [NOTICE](https://github.com/oxc-project/tsrs/blob/v7.1.0/NOTICE). This repository has no separate license file for its host and build scripts.
