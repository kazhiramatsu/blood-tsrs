# blood-tsrs KPIs

[b1e184b](https://github.com/kazhiramatsu/blood-tsrs/commit/b1e184b20cb40c453b8d2113700f3a460c3e81bb) · [Actions run 53134661789](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53134661789) · [History](history.tsv) · [Method](https://github.com/kazhiramatsu/blood-tsrs/blob/b1e184b20cb40c453b8d2113700f3a460c3e81bb/BENCHMARKS.md)

Each single-check ratio is the geometric mean of four ratios of medians, excluding startup. The baseline is the published tsrs CLI unless specified. A time ratio of 1.5 means the numerator took 50% longer. For 1 worker time / 4 workers, a larger ratio means more speedup. The batch rows use TSRS_FAST=1.

The Wasmer and Wasmtime rows divide blood-tsrs by the named runtime for the same published Wasm. All three compile before timing. Lower time and peak RSS ratios favor blood-tsrs.

| Measurement | ARM64 | x64 |
|---|---:|---:|
| Full check time / published native | 1.486× | 1.487× |
| Full check SIMD time / published native | 1.466× | 1.500× |
| Full check peak RSS / published native | 1.079× | 1.077× |
| Full check SIMD instructions / npm | 0.979× | 0.974× |
| Full check time / Cargo release | 1.303× | 1.317× |
| --noCheck time / published native | 1.404× | 1.457× |
| --noCheck SIMD time / published native | 1.372× | 1.429× |
| --noCheck peak RSS / published native | 1.229× | 1.263× |
| --noCheck SIMD instructions / npm | 0.958× | 0.949× |
| --noCheck time / Cargo release | 1.326× | 1.367× |
| TSRS_FAST=1 time / default | 1.014× | 1.025× |
| TSRS_FAST=1 time / native fast | 1.496× | 1.553× |
| mixed batch, 1 worker time / 4 workers | 1.580× | 1.343× |
| mixed batch, 4 workers peak RSS / 1 worker | 1.240× | 1.227× |
| balanced batch, 1 worker time / 4 workers | 2.354× | 1.806× |
| balanced batch, 4 workers peak RSS / 1 worker | 1.873× | 1.856× |
| Full check time / Wasmer | 0.582× | 0.555× |
| Full check time / Wasmtime | 0.758× | 0.764× |
| Full check peak RSS / Wasmer | 0.519× | 0.517× |
| Full check peak RSS / Wasmtime | 0.862× | 0.834× |
| TSRS_FAST=1 time / Wasmer | 0.585× | 0.561× |
| TSRS_FAST=1 time / Wasmtime | 0.764× | 0.764× |
| TSRS_FAST=1 peak RSS / Wasmer | 0.506× | 0.503× |
| TSRS_FAST=1 peak RSS / Wasmtime | 0.827× | 0.807× |
| --noCheck time / Wasmer | 0.451× | 0.449× |
| --noCheck time / Wasmtime | 0.772× | 0.790× |
| --noCheck peak RSS / Wasmer | 0.489× | 0.497× |
| --noCheck peak RSS / Wasmtime | 0.848× | 0.856× |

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
