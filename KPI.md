# blood-tsrs KPIs

[75b835d](https://github.com/kazhiramatsu/blood-tsrs/commit/75b835dc1588bc1bf64cb116f33490d6f48f4bd4) · [Actions run 53244304152](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53244304152) · [History](history.tsv) · [Method](https://github.com/kazhiramatsu/blood-tsrs/blob/75b835dc1588bc1bf64cb116f33490d6f48f4bd4/BENCHMARKS.md)

Each single-check ratio is the geometric mean of four ratios of medians, excluding startup. The baseline is the published tsrs CLI unless specified. A time ratio of 1.5 means the numerator took 50% longer. For 1 worker time / 4 workers, a larger ratio means more speedup. The batch rows use TSRS_FAST=1.

The Wasmer and Wasmtime rows divide blood-tsrs by the named runtime for the same published Wasm. All three compile before timing. Lower time and peak RSS ratios favor blood-tsrs.

| Measurement | ARM64 | x64 |
|---|---:|---:|
| Full check time / published native | 1.490× | 1.530× |
| Full check SIMD time / published native | 1.461× | 1.531× |
| Full check peak RSS / published native | 1.078× | 1.079× |
| Full check SIMD instructions / npm | 0.978× | 0.974× |
| Full check time / Cargo release | 1.302× | 1.306× |
| --noCheck time / published native | 1.444× | 1.508× |
| --noCheck SIMD time / published native | 1.407× | 1.482× |
| --noCheck peak RSS / published native | 1.212× | 1.272× |
| --noCheck SIMD instructions / npm | 0.958× | 0.948× |
| --noCheck time / Cargo release | 1.345× | 1.415× |
| TSRS_FAST=1 time / default | 1.021× | 1.009× |
| TSRS_FAST=1 time / native fast | 1.516× | 1.546× |
| mixed batch, 1 worker time / 4 workers | 1.586× | 1.382× |
| mixed batch, 4 workers peak RSS / 1 worker | 1.233× | 1.220× |
| balanced batch, 1 worker time / 4 workers | 2.311× | 1.797× |
| balanced batch, 4 workers peak RSS / 1 worker | 1.893× | 1.887× |
| Full check time / Wasmer | 0.567× | 0.588× |
| Full check time / Wasmtime | 0.722× | 0.734× |
| Full check peak RSS / Wasmer | 0.518× | 0.517× |
| Full check peak RSS / Wasmtime | 0.844× | 0.806× |
| TSRS_FAST=1 time / Wasmer | 0.575× | 0.595× |
| TSRS_FAST=1 time / Wasmtime | 0.728× | 0.753× |
| TSRS_FAST=1 peak RSS / Wasmer | 0.505× | 0.503× |
| TSRS_FAST=1 peak RSS / Wasmtime | 0.855× | 0.796× |
| --noCheck time / Wasmer | 0.460× | 0.508× |
| --noCheck time / Wasmtime | 0.740× | 0.814× |
| --noCheck peak RSS / Wasmer | 0.488× | 0.493× |
| --noCheck peak RSS / Wasmtime | 0.852× | 0.813× |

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
