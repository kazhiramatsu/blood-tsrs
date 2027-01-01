# blood-tsrs KPIs

[b1753ec](https://github.com/kazhiramatsu/blood-tsrs/commit/b1753ec6ca2d91a4ccca1677ae3014af9d37d17d) · [Actions run 53090055139](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53090055139) · [History](history.tsv) · [Method](https://github.com/kazhiramatsu/blood-tsrs/blob/b1753ec6ca2d91a4ccca1677ae3014af9d37d17d/BENCHMARKS.md)

Each single-check ratio is the geometric mean of four ratios of medians, excluding startup. The baseline is the published tsrs CLI unless specified. A time ratio of 1.5 means the numerator took 50% longer. For 1 worker time / 4 workers, a larger ratio means more speedup. The batch rows use TSRS_FAST=1.

| Measurement | ARM64 | x64 |
|---|---:|---:|
| Full check time / published native | 1.510× | 1.442× |
| Full check SIMD time / published native | 1.482× | 1.457× |
| Full check peak RSS / published native | 1.079× | 1.077× |
| Full check SIMD instructions / npm | 0.979× | 0.974× |
| Full check time / Cargo release | 1.323× | 1.285× |
| --noCheck time / published native | 1.448× | 1.423× |
| --noCheck SIMD time / published native | 1.402× | 1.400× |
| --noCheck peak RSS / published native | 1.210× | 1.258× |
| --noCheck SIMD instructions / npm | 0.959× | 0.949× |
| --noCheck time / Cargo release | 1.354× | 1.367× |
| TSRS_FAST=1 time / default | 1.016× | 1.009× |
| TSRS_FAST=1 time / native fast | 1.520× | 1.496× |
| mixed batch, 1 worker time / 4 workers | 1.593× | 1.324× |
| mixed batch, 4 workers peak RSS / 1 worker | 1.241× | 1.225× |
| balanced batch, 1 worker time / 4 workers | 2.385× | 1.636× |
| balanced batch, 4 workers peak RSS / 1 worker | 1.919× | 1.809× |

## Measurements

| Suite | ARM64 | x64 |
|---|---|---|
| Full check | [Results](ARM64/single/summary.md) · [Times](ARM64/single/times.tsv) | [Results](X64/single/summary.md) · [Times](X64/single/times.tsv) |
| --noCheck | [Results](ARM64/frontend/summary.md) · [Times](ARM64/frontend/times.tsv) | [Results](X64/frontend/summary.md) · [Times](X64/frontend/times.tsv) |
| Cargo release | [Results](ARM64/cargo-single/summary.md) · [Times](ARM64/cargo-single/times.tsv) | [Results](X64/cargo-single/summary.md) · [Times](X64/cargo-single/times.tsv) |
| Cargo release with --noCheck | [Results](ARM64/cargo-frontend/summary.md) · [Times](ARM64/cargo-frontend/times.tsv) | [Results](X64/cargo-frontend/summary.md) · [Times](X64/cargo-frontend/times.tsv) |
| Fast preset | [Results](ARM64/fast/summary.md) · [Times](ARM64/fast/times.tsv) | [Results](X64/fast/summary.md) · [Times](X64/fast/times.tsv) |
| Independent requests | [Results](ARM64/parallel/summary.md) · [Times](ARM64/parallel/times.tsv) | [Results](X64/parallel/summary.md) · [Times](X64/parallel/times.tsv) |

Instruction ratios use retired user instructions on ARM64 and separate Cachegrind runs on x64. See [ARM64](ARM64/runner.txt) and [x64](X64/runner.txt) runner details before comparing different runs.
