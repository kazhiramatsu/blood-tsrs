# blood-tsrs KPIs

[423a2a8](https://github.com/kazhiramatsu/blood-tsrs/commit/423a2a84f54e1a0ec0f92a0e971d74bd7c30fbaa) · [Actions run 53107752467](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53107752467) · [History](history.tsv) · [Method](https://github.com/kazhiramatsu/blood-tsrs/blob/423a2a84f54e1a0ec0f92a0e971d74bd7c30fbaa/BENCHMARKS.md)

Each single-check ratio is the geometric mean of four ratios of medians, excluding startup. The baseline is the published tsrs CLI unless specified. A time ratio of 1.5 means the numerator took 50% longer. For 1 worker time / 4 workers, a larger ratio means more speedup. The batch rows use TSRS_FAST=1.

| Measurement | ARM64 | x64 |
|---|---:|---:|
| Full check time / published native | 1.511× | 1.450× |
| Full check SIMD time / published native | 1.491× | 1.442× |
| Full check peak RSS / published native | 1.079× | 1.078× |
| Full check SIMD instructions / npm | 0.979× | 0.974× |
| Full check time / Cargo release | 1.325× | 1.311× |
| --noCheck time / published native | 1.431× | 1.422× |
| --noCheck SIMD time / published native | 1.393× | 1.419× |
| --noCheck peak RSS / published native | 1.229× | 1.263× |
| --noCheck SIMD instructions / npm | 0.958× | 0.949× |
| --noCheck time / Cargo release | 1.343× | 1.403× |
| TSRS_FAST=1 time / default | 1.018× | 0.994× |
| TSRS_FAST=1 time / native fast | 1.531× | 1.477× |
| mixed batch, 1 worker time / 4 workers | 1.578× | 1.351× |
| mixed batch, 4 workers peak RSS / 1 worker | 1.236× | 1.227× |
| balanced batch, 1 worker time / 4 workers | 2.301× | 1.763× |
| balanced batch, 4 workers peak RSS / 1 worker | 1.854× | 1.852× |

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
