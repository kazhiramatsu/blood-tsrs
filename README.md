# blood-tsrs

Check TypeScript projects on Linux with [tsrs 7.1.0](https://github.com/oxc-project/tsrs/tree/v7.1.0) compiled from WebAssembly to Blood by [wasm2blood](https://github.com/kazhiramatsu/wasm2blood). The resulting executable runs on ARM64 or x64 without Node.js or a separate Wasm runtime.

This project maintains the host, build and [performance comparisons](BENCHMARKS.md). The upstream team maintains the TypeScript checker. The host and measurements started in [wasm2blood](https://github.com/kazhiramatsu/wasm2blood/tree/9fc04f7/harness).

## Run the checker

Download an artifact from [Build tsrs](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/build.yml). Choose `tsrs-linux-ARM64` for ARM64 or `tsrs-linux-X64` for x64. Unzip the artifact and extract its tarball on Linux. For example, the x64 build of the published module uses the following paths.

```sh
tar -xzf tsrs-wasm2blood-7.1.0-linux-x86_64-npm.tar.gz
cd tsrs-wasm2blood-7.1.0-linux-x86_64-npm
sha256sum -c SHA256SUMS
exe="$PWD/tsrs"
```

Set `PROJECT` to the absolute path of a trusted source tree. Keep it unchanged while the checker runs. The [host](https://github.com/kazhiramatsu/blood-tsrs/blob/main/host/imports.blood) is read-only and rejects parent traversal and symbolic links below the root. Use `--noEmit` for every check.

```sh
cd "$PROJECT"
export TSRS_BENCH_ROOT="$PWD"
"$exe" --noEmit --strict src/main.ts
```

### Check several entry points in parallel

```sh
BLOOD_THREADS=2 TSRS_FAST=1 "$exe" --blood-batch \
  --noEmit --strict src/main.ts --blood-next --noEmit --strict tests/check.ts
```

`--blood-next` separates independent requests. The [worker pool](https://github.com/kazhiramatsu/blood-tsrs/blob/main/host/app/main.blood) creates one instance per request, preserves output order and returns the first nonzero status in that order. A single request uses one worker. `TSRS_FAST=1` selects the tsrs `--fast` preset. All builds preserve the original allocator with `--keep-malloc`.

## Build on GitHub Actions

Run [Build tsrs](https://github.com/kazhiramatsu/blood-tsrs/actions/workflows/build.yml) manually. One x64 runner prepares the input. Both CPU jobs check its SHA-256 before translation. The build harness fetches [the pinned converter](https://github.com/kazhiramatsu/wasm2blood/tree/9fc04f7/converter) and builds it with Blood 0.0.28. Only the converter package is checked out. No sibling checkout is required.

| Input | Source |
|---|---|
| `npm` | Published `@tsrs/wasm@7.1.0`. Start here. |
| `source` | Rebuild the published module from the pinned Rust source and verify the same digest. |
| `simd128` | Rebuild with `+simd128` and verify the separate SIMD digest. |

The [Blood build script](https://github.com/kazhiramatsu/blood-tsrs/blob/main/harness/blood/tsrs_build.blood) runs through `./harness.sh`. In a clean Ubuntu 24.04 GitHub Actions job with Clang 18, LLD 18, the Clang profile runtime and LLVM 18 on PATH, choose one of these commands.

```sh
ulimit -s 262144
./harness.sh build
./harness.sh build --from-source
./harness.sh build --simd128
```

Add `--wasm-only` to stop after writing `target/harness/tsrs-input-<module>/tsrs.wasm`. The [source build](https://github.com/kazhiramatsu/blood-tsrs/blob/main/harness/blood/tsrs_wasm.blood) uses Git and rustup. It checks out [tsrs a65767f](https://github.com/oxc-project/tsrs/tree/a65767fabed748f84e7293abfa4c853a02f560be) under `RUNNER_TEMP` and follows the [release recipe](https://github.com/oxc-project/tsrs/blob/a65767fabed748f84e7293abfa4c853a02f560be/tools/wasm/build.sh). It uses Rust 1.100.1, `wasm32-wasip1`, `opt-level=s`, fat LTO, one codegen unit and Binaryen 133 `-Os`. The SIMD build adds `-C target-feature=+simd128`.

| Module | Bytes | SHA-256 |
|---|---:|---|
| npm and source | 10,201,598 | `7fe978aa6c8af729e6cf65372693ae385daffd872d0351d13fd0c130f611149f` |
| simd128 | 10,170,886 | `16b2ec4e179774fdb269941290e7c9e32cfe4b7d2ea93fc2e10c8c5ea7eaadea` |

The converter keeps the guest allocator and supplies `std.sys.Fs` to `tsrs_host:fs` and its callers. Blood uses ThinLTO for both the instrumented and final builds. Profile-guided optimization (PGO) trains on `typescript@5.9.3/lib/typescript.d.ts`, separate from the measured projects. A successful build checks the version, a valid input and a two-request batch with a TS2322 diagnostic and exit status 2.

Each job writes `target/harness/tsrs-wasm2blood-7.1.0-linux-<cpu>-<module>.tar.gz`. The archive contains the executable, input Wasm, `BUILD.txt` with pinned revisions and compiler flags, documentation, checksums and upstream `LICENSE` and `NOTICE` files. Save the tarball before the CI artifact expires.

In the same job, `./harness.sh run "$PROJECT" --noEmit src/main.ts` reuses the last built executable or builds the published module on first use. It infers batch mode from `--blood-next`.

## Performance

Over four TypeScript entry points on one logical CPU, the published module compiled by wasm2blood took 1.49× the elapsed time of published native tsrs on ARM64 and 1.48× on x64. In a separate ARM64 run it took 1.24× the time of a standard Cargo release build. The [benchmark report](BENCHMARKS.md) covers the compiler settings, workloads, worker counts and limitations of each comparison.

## Development

Use `./harness.sh lint` for local type checking and linting. `./harness.sh setup` builds the pinned converter into `target/wasm2blood`. The build and check commands run this setup automatically. The [host tests](https://github.com/kazhiramatsu/blood-tsrs/blob/main/harness/blood/tsrs_host_tests.blood) use small Wasm modules to exercise output order, exit codes, directory handling and read-only imports. GitHub Actions runs them with `./harness.sh check`. Run full builds and performance measurements on GitHub Actions.
