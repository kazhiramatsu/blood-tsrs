# blood-tsrs

[![CI](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/check.yml/badge.svg?branch=main)](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/check.yml) [![KPI](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/kpi.yml/badge.svg?branch=main)](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/kpi.yml) [![Build tsrs](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/build.yml)

## What is blood-tsrs?

blood-tsrs turns [tsrs 7.1.0](https://github.com/oxc-project/tsrs/tree/v7.1.0) into a Linux executable that checks TypeScript projects without Node.js or a separate WebAssembly runtime.

[Quick Start](#quick-start) · [Examples](#examples) · [Parallel checks](#parallel-checks-with-ordered-output) · [Performance](#performance) · [Limitations](#compatibility--limitations)

## Why blood-tsrs?

- **Deploy one executable.** Copy `tsrs` to a Linux runner. The TypeScript standard library declarations are built in.
- **Keep diagnostics in order.** Check independent entry points in parallel and collect their output in the order you requested.
- **Keep the project read-only.** Choose the directory the checker can read. Each request gets its own Wasm memory, file handles and output buffers.
- **Make comparisons repeatable.** Pin the checker, converter and training data. Verify diagnostics, exit codes and input files before timing a check.

## Quick Start

Use Linux x64 or ARM64 with `tar` and `sha256sum`. The builds run on Ubuntu 24.04. You need GitHub access to download an artifact.

### 1. Get the executable

Choose a successful **Build tsrs 7.1.0 from npm** run in [Build tsrs](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/build.yml). This [verified build](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52947530810) is one example. Download `tsrs-linux-X64` for x64 or `tsrs-linux-ARM64` for ARM64. Unzip the download, then run these commands in the directory containing the tarball.

```sh
name="tsrs-wasm2blood-7.1.0-linux-$(uname -m)-npm"
tar -xzf "$name.tar.gz"
cd "$name"
sha256sum -c SHA256SUMS
exe="$PWD/tsrs"
```

### 2. Run your first check

```sh
demo=$(mktemp -d)
cd "$demo"
export TSRS_BENCH_ROOT="$PWD"
printf 'const n: number = 1\n' > ok.ts
"$exe" --version
"$exe" --noEmit --strict ok.ts
```

The version includes `tsrs 7.1.0`. A successful check prints nothing and exits with status 0. Keep this shell open for the examples.

## Examples

### See a type error

```sh
printf 'const n: string = 1\n' > bad.ts
"$exe" --noEmit --strict --pretty false bad.ts
```

The checker reports `TS2322` for `bad.ts` and exits with status 2.

### Check an existing project

Set `PROJECT` to an absolute path and choose an entry point. A subshell keeps the example project and its settings separate.

```sh
PROJECT=/absolute/path/to/project
(
  cd "$PROJECT" || exit 1
  export TSRS_BENCH_ROOT="$PWD"
  "$exe" --noEmit --strict src/main.ts
)
```

### Try the tsrs fast preset

```sh
TSRS_FAST=1 "$exe" --noEmit --strict ok.ts
"$exe" --fast --noEmit --strict ok.ts
```

These select the same tsrs preset. Use `--fast false` to override the environment. The preset changes compiler behavior and its effect on elapsed time [varies by project](BENCHMARKS.md#fast-preset-and-independent-checks).

## Parallel checks with ordered output

Run two independent checks in one process. Separate requests with `--blood-next` and include `--noEmit` in each one.

```sh
BLOOD_THREADS=2 "$exe" --blood-batch \
  --noEmit --strict ok.ts --blood-next --noEmit --pretty false bad.ts
```

The [worker pool](host/app/main.blood) can finish the checks in either order. It replays stdout and stderr in **request order** and returns the first nonzero status in that order. Here only `bad.ts` reports an error, so the batch exits with status 2. A single check always runs on one worker.

## Performance

[Latest KPIs](https://github.com/kazhiramatsu/blood-tsrs/blob/kpi/KPI.md) · [Run history](https://github.com/kazhiramatsu/blood-tsrs/blob/kpi/history.tsv) · [Method and earlier results](BENCHMARKS.md)

In the [first standalone run](BENCHMARKS.md#first-standalone-run), a single check took **1.535× the published native time on ARM64** and **1.598× on x64**. The default build uses the published Wasm. Each row below is the geometric mean of four per-entry ratios of medians on one logical CPU. Lower is better.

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

- The [Linux host](host/imports.blood) targets the file protocol in `@tsrs/wasm@7.1.0`. Builds are tested on Ubuntu 24.04 x64 and ARM64. The Linux host uses `/proc/self/fd`.
- Run from a trusted, stable directory. Set `TSRS_BENCH_ROOT` to its absolute path. Parent traversal and symlinks below the root are rejected. Keep dependencies inside the root and leave the tree unchanged during checks.
- Use `--noEmit`. The host does not write JavaScript, declarations or incremental build files. Each request starts fresh.
- Parallelism applies to independent requests. A large request can determine the total duration of a batch.

## How it works

1. The [build script](harness/blood/tsrs_wasm.blood) verifies the Wasm input. The default comes from npm. Two optional builds compile pinned upstream Rust source for `wasm32-wasip1`.
2. [wasm2blood](https://github.com/kazhiramatsu/wasm2blood) translates the module to Blood with `--keep-malloc --fs-import tsrs_host:fs`. The guest keeps its allocator. The host supplies file access to the selected import and its callers.
3. Blood builds the [host and guest](harness/blood/tsrs.blood) with ThinLTO. Profile-guided optimization trains on `typescript@5.9.3/lib/typescript.d.ts`, separate from the measured projects.
4. The [application](host/app/main.blood) sends each request to a new instance, collects diagnostics and closes that instance’s file handles.

The upstream tsrs contributors maintain the checker. This host and its [first measurements](https://github.com/kazhiramatsu/wasm2blood/tree/9fc04f7/harness) started in wasm2blood, whose design draws on [@goccy’s wasm2go](https://github.com/goccy/wasm2go).

## Development & License

### Build on GitHub Actions

Open [Build tsrs](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/build.yml), choose **Run workflow** and select an input. An x64 job prepares the Wasm. Each platform verifies its SHA-256 before translation. The [build harness](harness/blood/tools.blood) fetches only the [pinned converter package](https://github.com/kazhiramatsu/wasm2blood/tree/9fc04f7/converter) and builds it with Blood 0.0.28. No sibling checkout is required.

| Input | Source |
|---|---|
| `npm` | Published `@tsrs/wasm@7.1.0` |
| `source` | Rebuild from pinned Rust source and verify the npm digest |
| `simd128` | Rebuild with `+simd128` and verify the SIMD digest |

A build checks the version, a valid input and a two-request batch with a TS2322 diagnostic and exit status 2. In the [six Linux builds](BENCHMARKS.md#standalone-package-verification), the source build reproduced the npm Wasm byte for byte. The executable hashes differed.

Each tarball contains the executable, Wasm, `BUILD.txt` with revisions and flags, documentation, checksums and upstream notices. Save it before the CI artifact expires.

<details>
<summary>Reproduce the build in a Linux GitHub Actions job</summary>

The [Blood build script](harness/blood/tsrs_build.blood) runs through `./harness.sh`. In a clean Ubuntu 24.04 GitHub Actions job with Clang 18, LLD 18, the Clang profile runtime and LLVM 18 on PATH, choose one of these commands.

```sh
ulimit -s 262144
./harness.sh build
./harness.sh build --from-source
./harness.sh build --simd128
```

Add `--wasm-only` to stop after writing `target/harness/tsrs-input-<module>/tsrs.wasm`. The [source build](harness/blood/tsrs_wasm.blood) uses Git and rustup. It checks out [tsrs a65767f](https://github.com/oxc-project/tsrs/tree/a65767fabed748f84e7293abfa4c853a02f560be) under `RUNNER_TEMP` and follows the [release recipe](https://github.com/oxc-project/tsrs/blob/a65767fabed748f84e7293abfa4c853a02f560be/tools/wasm/build.sh). It uses Rust 1.100.1, `wasm32-wasip1`, `opt-level=s`, fat LTO, one codegen unit and Binaryen 133 `-Os`. The SIMD build adds `-C target-feature=+simd128`.

| Module | Bytes | SHA-256 |
|---|---:|---|
| npm and source | 10,201,598 | `7fe978aa6c8af729e6cf65372693ae385daffd872d0351d13fd0c130f611149f` |
| simd128 | 10,170,886 | `16b2ec4e179774fdb269941290e7c9e32cfe4b7d2ea93fc2e10c8c5ea7eaadea` |

The output is `target/harness/tsrs-wasm2blood-7.1.0-linux-<cpu>-<module>.tar.gz`. In the same job, `./harness.sh run "$PROJECT" --noEmit src/main.ts` reuses the last executable or builds the published module on first use. It infers batch mode from `--blood-next`.

</details>

### CI and KPIs

[CI](.github/workflows/check.yml) runs `./harness.sh check` on Linux x64 and ARM64. The [host tests](harness/blood/tsrs_host_tests.blood) use small Wasm modules to check output order, exit codes, directory handling and read-only imports. Changes to the build, host or measurements on `main` also run [KPI](.github/workflows/kpi.yml). The [measurement harness](harness/blood/kpi.blood) verifies both packages, source lists, diagnostics and exit codes. A successful run on `main` publishes its [comparisons](https://github.com/kazhiramatsu/blood-tsrs/blob/kpi/KPI.md) and [history](https://github.com/kazhiramatsu/blood-tsrs/blob/kpi/history.tsv) to the `kpi` branch.

Use `./harness.sh lint` locally for type checking and linting. `./harness.sh setup` builds the pinned converter into `target/wasm2blood`. Run full builds, tests and measurements on GitHub Actions.

### License

The executable archives include the upstream tsrs [Apache License 2.0](https://github.com/oxc-project/tsrs/blob/v7.1.0/LICENSE) and [NOTICE](https://github.com/oxc-project/tsrs/blob/v7.1.0/NOTICE). This repository has no separate license file for its host and build scripts.
