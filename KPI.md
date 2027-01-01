# blood-tsrs KPIs

[99ae884](https://github.com/kazhiramatsu/blood-tsrs/commit/99ae884c0ecf4bc835c7fff6bb4e3d0142503a26) · [Actions run 53112194586](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53112194586) · [History](history.tsv) · [Method](https://github.com/kazhiramatsu/blood-tsrs/blob/99ae884c0ecf4bc835c7fff6bb4e3d0142503a26/BENCHMARKS.md)

Each single-check ratio is the geometric mean of four ratios of medians, excluding startup. The baseline is the published tsrs CLI unless specified. A time ratio of 1.5 means the numerator took 50% longer. For 1 worker time / 4 workers, a larger ratio means more speedup. The batch rows use TSRS_FAST=1.

The Wasmer and Wasmtime rows divide blood-tsrs by the named runtime for the same published Wasm. All three compile before timing. Lower time and peak RSS ratios favor blood-tsrs.

| Measurement | ARM64 | x64 |
|---|---:|---:|
| Full check time / published native | 1.508× | 1.493× |
| Full check SIMD time / published native | 1.479× | 1.460× |
| Full check peak RSS / published native | 1.079× | 1.059× |
| Full check SIMD instructions / npm | 0.979× | 0.973× |
| Full check time / Cargo release | 1.325× | 1.353× |
| --noCheck time / published native | 1.421× | 1.445× |
| --noCheck SIMD time / published native | 1.376× | 1.445× |
| --noCheck peak RSS / published native | 1.216× | 1.245× |
| --noCheck SIMD instructions / npm | 0.958× | 0.947× |
| --noCheck time / Cargo release | 1.346× | 1.413× |
| TSRS_FAST=1 time / default | 1.019× | 0.983× |
| TSRS_FAST=1 time / native fast | 1.518× | 1.459× |
| mixed batch, 1 worker time / 4 workers | 1.598× | 1.448× |
| mixed batch, 4 workers peak RSS / 1 worker | 1.241× | 1.225× |
| balanced batch, 1 worker time / 4 workers | 2.363× | 1.806× |
| balanced batch, 4 workers peak RSS / 1 worker | 1.891× | 1.879× |
| Full check time / Wasmer | 0.585× | 0.607× |
| Full check time / Wasmtime | 0.756× | 0.793× |
| Full check peak RSS / Wasmer | 0.519× | 0.517× |
| Full check peak RSS / Wasmtime | 0.843× | 0.807× |
| TSRS_FAST=1 time / Wasmer | 0.588× | 0.595× |
| TSRS_FAST=1 time / Wasmtime | 0.759× | 0.780× |
| TSRS_FAST=1 peak RSS / Wasmer | 0.506× | 0.503× |
| TSRS_FAST=1 peak RSS / Wasmtime | 0.824× | 0.798× |
| --noCheck time / Wasmer | 0.448× | 0.519× |
| --noCheck time / Wasmtime | 0.754× | 0.852× |
| --noCheck peak RSS / Wasmer | 0.491× | 0.491× |
| --noCheck peak RSS / Wasmtime | 0.851× | 0.810× |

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
