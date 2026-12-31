# blood-tsrs KPIs

[91c00ad](https://github.com/kazhiramatsu/blood-tsrs/commit/91c00ad94fd19e64eb3f67f3ef0e0d45c192b228) · [Actions run 52947980158](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/52947980158) · [History](history.tsv) · [Method](https://github.com/kazhiramatsu/blood-tsrs/blob/91c00ad94fd19e64eb3f67f3ef0e0d45c192b228/BENCHMARKS.md)

Each single-check ratio is the geometric mean of four ratios of medians, excluding startup. The baseline is the published tsrs CLI unless specified. A time ratio of 1.5 means the numerator took 50% longer. For 1 worker time / 4 workers, a larger ratio means more speedup. The batch rows use TSRS_FAST=1.

| Measurement | ARM64 | x64 |
|---|---:|---:|
| Full check time / published native | 1.535× | 1.598× |
| Full check SIMD time / published native | 1.537× | 1.589× |
| Full check peak RSS / published native | 1.082× | 1.081× |
| Full check SIMD instructions / npm | 0.980× | 0.974× |
| Full check time / Cargo release | 1.348× | 1.255× |
| --noCheck time / published native | 1.470× | 1.540× |
| --noCheck SIMD time / published native | 1.457× | 1.541× |
| --noCheck peak RSS / published native | 1.228× | 1.272× |
| --noCheck SIMD instructions / npm | 0.961× | 0.948× |
| --noCheck time / Cargo release | 1.372× | 1.370× |
| TSRS_FAST=1 time / default | 1.019× | 1.007× |
| TSRS_FAST=1 time / native fast | 1.559× | 1.584× |
| mixed batch, 1 worker time / 4 workers | 1.597× | 1.371× |
| mixed batch, 4 workers peak RSS / 1 worker | 1.244× | 1.221× |
| balanced batch, 1 worker time / 4 workers | 2.352× | 1.686× |
| balanced batch, 4 workers peak RSS / 1 worker | 1.896× | 1.846× |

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
