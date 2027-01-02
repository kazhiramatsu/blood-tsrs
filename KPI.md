# blood-tsrs KPIs

[1ad85a4](https://github.com/kazhiramatsu/blood-tsrs/commit/1ad85a4ffb8dfaaf663ec6aeff2a5d914d1cc664) · [Actions run 53292051463](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53292051463) · [History](history.tsv) · [Method](https://github.com/kazhiramatsu/blood-tsrs/blob/1ad85a4ffb8dfaaf663ec6aeff2a5d914d1cc664/BENCHMARKS.md)

Each single-check ratio is the geometric mean of four ratios of medians, excluding startup. The baseline is the published tsrs CLI unless specified. A time ratio of 1.5 means the numerator took 50% longer. For 1 worker time / 4 workers, a larger ratio means more speedup. The batch rows use TSRS_FAST=1.

The Wasmer and Wasmtime rows divide blood-tsrs by the named runtime for the same published Wasm. All three compile before timing. Lower time and peak RSS ratios favor blood-tsrs.

| Measurement | ARM64 | x64 |
|---|---:|---:|
| Full check time / published native | 1.458× | 1.470× |
| Full check SIMD time / published native | 1.445× | 1.457× |
| Full check peak RSS / published native | 1.080× | 1.079× |
| Full check SIMD instructions / npm | 0.980× | 0.973× |
| Full check time / Cargo release | 1.281× | 1.325× |
| --noCheck time / published native | 1.403× | 1.419× |
| --noCheck SIMD time / published native | 1.366× | 1.383× |
| --noCheck peak RSS / published native | 1.205× | 1.263× |
| --noCheck SIMD instructions / npm | 0.961× | 0.946× |
| --noCheck time / Cargo release | 1.325× | 1.387× |
| TSRS_FAST=1 time / default | 1.020× | 0.993× |
| TSRS_FAST=1 time / native fast | 1.472× | 1.500× |
| mixed batch, 1 worker time / 4 workers | 1.618× | 1.365× |
| mixed batch, 4 workers peak RSS / 1 worker | 1.242× | 1.229× |
| balanced batch, 1 worker time / 4 workers | 2.262× | 1.783× |
| balanced batch, 4 workers peak RSS / 1 worker | 1.861× | 1.870× |
| Full check time / Wasmer | 0.563× | 0.563× |
| Full check time / Wasmtime | 0.725× | 0.754× |
| Full check peak RSS / Wasmer | 0.516× | 0.516× |
| Full check peak RSS / Wasmtime | 0.844× | 0.832× |
| TSRS_FAST=1 time / Wasmer | 0.572× | 0.567× |
| TSRS_FAST=1 time / Wasmtime | 0.736× | 0.777× |
| TSRS_FAST=1 peak RSS / Wasmer | 0.504× | 0.503× |
| TSRS_FAST=1 peak RSS / Wasmtime | 0.848× | 0.812× |
| --noCheck time / Wasmer | 0.460× | 0.458× |
| --noCheck time / Wasmtime | 0.749× | 0.816× |
| --noCheck peak RSS / Wasmer | 0.484× | 0.500× |
| --noCheck peak RSS / Wasmtime | 0.828× | 0.846× |

## Measurements

| Suite | ARM64 | x64 |
|---|---|---|
| Full check | [Results](ARM64/single/summary.md) · [Times](ARM64/single/times.tsv) | [Results](X64/single/summary.md) · [Times](X64/single/times.tsv) |
| --noCheck | [Results](ARM64/frontend/summary.md) · [Times](ARM64/frontend/times.tsv) | [Results](X64/frontend/summary.md) · [Times](X64/frontend/times.tsv) |
| Cargo release | [Results](ARM64/cargo-single/summary.md) · [Times](ARM64/cargo-single/times.tsv) | [Results](X64/cargo-single/summary.md) · [Times](X64/cargo-single/times.tsv) |
| Cargo release with --noCheck | [Results](ARM64/cargo-frontend/summary.md) · [Times](ARM64/cargo-frontend/times.tsv) | [Results](X64/cargo-frontend/summary.md) · [Times](X64/cargo-frontend/times.tsv) |
| Fast preset | [Results](ARM64/fast/summary.md) · [Times](ARM64/fast/times.tsv) | [Results](X64/fast/summary.md) · [Times](X64/fast/times.tsv) |
| Independent requests | [Results](ARM64/parallel/summary.md) · [Times](ARM64/parallel/times.tsv) | [Results](X64/parallel/summary.md) · [Times](X64/parallel/times.tsv) |
| Wasmer and Wasmtime | [Results](ARM64/runtimes/summary.md) · [Times](ARM64/runtimes/times.tsv) | [Results](X64/runtimes/summary.md) · [Times](X64/runtimes/times.tsv) |
| Wasmer and Wasmtime with TSRS_FAST=1 | [Results](ARM64/runtimes-fast/summary.md) · [Times](ARM64/runtimes-fast/times.tsv) | [Results](X64/runtimes-fast/summary.md) · [Times](X64/runtimes-fast/times.tsv) |
| Wasmer and Wasmtime with --noCheck | [Results](ARM64/runtimes-frontend/summary.md) · [Times](ARM64/runtimes-frontend/times.tsv) | [Results](X64/runtimes-frontend/summary.md) · [Times](X64/runtimes-frontend/times.tsv) |

Instruction ratios use retired user instructions on ARM64 and separate Cachegrind runs on x64. See [ARM64](ARM64/runner.txt) and [x64](X64/runner.txt) runner details before comparing different runs.
