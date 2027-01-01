# Plan for faster single-threaded type checking

**Focus the next experiments on work that survives native compilation.** The [generated-code audit](AUDIT.md) found 48–52% more user instructions than ordinary Cargo release on full checks, with fewer cycles per instruction. Both the guest and the host deserve separate experiments. Compare each candidate directly to current blood-tsrs on the same runner.

The [accumulator](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/docs/how-it-works.md#lowering-expressions) reduced [translation time by 2.4–4.1%](EXPERIMENTS.md#using-the-accumulator-while-reading-wasm) and produced identical source. The next objective is to reduce **elapsed time for a complete check** of a real project on one CPU. Use the [ordinary Cargo release](AUDIT.md#why-the-checker-takes-longer) as the primary native comparison and track the published PGO/BOLT build separately.

## Evidence so far

The [function-by-function check](AUDIT.md#where-the-copies-come-from) matched all bulk copies, scalar loads and scalar stores to the published Wasm. The [payload trace](AUDIT.md#bytes-requested-and-bytes-touched) located overlapping accesses in the runtime and large numbers of field transfers in the parser. Lowering adds no extra sites in those categories. The cost of each site, its actual use and native stack traffic still matter.

### Earlier profile

In the [date-fns profile](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53123382485), the three timing columns are full-check medians in milliseconds. The last column shows how much time blood-tsrs would have to save to match Cargo on that input, calculated as `1 − Cargo / blood-tsrs`.

| CPU | Published native | Cargo release | blood-tsrs | Reduction to match Cargo |
|---|---:|---:|---:|---:|
| Arm Neoverse N2 | 52.488 | 61.414 | 83.051 | 26.1% |
| AMD EPYC 9V74 | 57.278 | 67.676 | 89.771 | 24.6% |

The table below shows the **millions of instructions executed** in each function, including inlined work. Values are from `blood.hot.tsv` in the [ARM64](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53123382485/job/164503486086) and [x64](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53123382485/job/164503486389) Callgrind passes. The [symbol map](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52910904665) applies to the pinned npm Wasm only.

| Wasm function | ARM64 full | ARM64 `--noCheck` | x64 full | x64 `--noCheck` |
|---|---:|---:|---:|---:|
| 2157 · `Binder::declare_symbol_ex` | 23.17 | 23.17 | 27.03 | 27.03 |
| 7160 · `Parser::create_identifier_with_diagnostic` | 12.47 | 12.47 | 11.99 | 11.99 |
| 7886 · `Scanner::scan_byte_slash` | 11.69 | 11.68 | 13.41 | 13.41 |

These functions also run during parsing and binding. Use `--noCheck` for diagnosis and keep full checks as the deciding measurement. Even eliminating all work in function 2157 would touch only about 5% of date-fns instructions. A useful transformation needs other sites. The full locales check also brings `Checker::check_expression_ex` (2373) into focus. Keep its hot and cold fragments in the same accounting.

## 1. Rank the remaining costs

The [diagnostic workflows](AUDIT.md#reproducing-the-audit) already use [blood-tsrs b1e184b](https://github.com/kazhiramatsu/blood-tsrs/tree/b1e184b) and [wasm2blood 38b3da0](https://github.com/kazhiramatsu/wasm2blood/tree/38b3da0) as their baseline. Keep the untimed probes separate from the normal performance run.

- On the runner, join Wasm call sites and arguments from [`Lower.call`](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/converter/lower.blood#L671-L698) with actual instructions in the optimized caller and callee. Record unmatched sites separately. Keep compiler diagnostics and instrumentation out of timed binaries. Verify that profiling the translation produces identical output files.
- Distinguish incoming and outgoing arguments, CPU stack spills, linear-memory accesses, address calculations, and comparisons followed by branches. Count a machine instruction once. Keep uncertain cases separate. A stack-relative store alone does not prove a spill. An indexed operand alone does not prove guest memory use.
- Produce a ranked table per architecture with the number of eligible calls, dynamic frequency, affected instructions and fraction of whole-process instructions. Record branch misses and cycles separately where available. An instruction fraction cannot predict elapsed time.

[Comparing the callees](AUDIT.md#arguments-and-inlining) reduced the apparent binder gap on x64 to about 3%. Resolve the ARM64 context mismatch before relying on its inclusive costs.

**Pick the largest repeated, removable sequence on both CPUs.** Skip a proposal if LLVM already removes the work, it only occurs on cold paths, or the available evidence cannot identify it. Function numbers are diagnostic labels and must never drive converter behavior.

## 2. Try one narrowly scoped change

The [36-byte transfer experiment](AUDIT.md#what-happened-when-we-removed-the-overlap) is complete. The time ratio was 0.998819 on ARM64 and 1.012446 on x64. We reverted it. A new trial should target a different source of work.

### Avoid work before a file reply

The [first-use trace](AUDIT.md#file-command-and-startup-data) found zero fills overwritten by every incoming file and metadata reply. A possible upstream improvement is a guest receive path with a full-initialization contract. Verify all host implementations and failure paths before testing it. Preserve the existing host bounds checks and file-system safeguards. An arbitrary Wasm import provides no guarantee that it will initialize a buffer. Keep general Wasm lowering unchanged.

The [immediate overwrite scan](AUDIT.md#immediate-overwrites-and-self-stores) found no matching sites. For translator work, inspect the [package metadata site](AUDIT.md#hot-sites) across branch joins and aliases. First verify the work survives native compilation. Preserve trapping accesses, bounds checks and every observable write. Exclude speculative checkpoints whenever rollback can observe them. The 12 same-address stores have very low observed traffic and their native code remains unverified.

### Conditional candidate · omit proven constant arguments

In the [earlier ARM64 disassembly](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52923315183/job/163855405959), several callers of function 2157 write zeros to both `[sp + 8]` and `[sp + 16]` before the call. The [new source inspection](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53142731933/job/164563940375) found a literal zero for `p6` at 22 of 24 sites and for `p7` at 23 of 24 sites. **Neither parameter qualifies for unconditional removal.** Only try the following rule where every caller satisfies it and the affected calls are frequent enough to matter.

1. Begin with private, direct, nonrecursive calls. For one `i32` parameter, require an explicit `i32.const 0` at every call site. Skip any function with incomplete information, a reference, a wrapper, an export, an import, a start entry, a tail call or a special runtime role.
2. Collect literal positions during the [initial scan of direct calls](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/converter/validate.blood#L572-L584). The [call graph](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/converter/calls.blood) deduplicates edges, so inspect every actual call before that step. Merge the workers’ summaries in [the translation plan](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/converter/translate.blood#L185) before any output file is written. One unknown or conflicting value cancels the substitution. Preserve the original Wasm signature.
3. In the [Blood emitter](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/converter/emit.blood), remove the literal from the internal call and matching parameter from its internal signature. Initialize the original Wasm local to zero so later writes still work. Evaluate every remaining argument once, in order. Keep the original path for all unproven cases.
4. Inspect the compiled calls again. Stop if the compiler had already done the work or if total instructions and elapsed time fail to improve together.

If mixed callers account for most of the cost, evaluate a **separate** specialization trial. Select a single repeated literal pattern statically, keep the generic body for other callers, and track executable text size, compilation time and memory. No runtime guard is needed for a proven literal. Reject a win confined to the specialized body if the whole process gets slower.

### Independent candidates and proof obligations

| Observed cost | Next independent trial | Condition for proceeding |
|---|---|---|
| Copied bytes are overwritten before any observed read | Check one fixed range inside one basic block for a full later overwrite. | Prove that no operation can read or expose any affected byte in between. Preserve source reads and bounds checks that can trap. Treat unknown aliases and host calls as barriers. |
| File paths are copied and rechecked during resolution | Measure the cost of allocating path components in one Linux host operation. | Preserve directory-handle lifetimes, symlink restrictions, the root boundary and the existing guest ABI. Compare whole-check user time, system time and file counts. |
| A caller immediately reloads a result that a direct callee wrote to linear memory | Return a copy of one stored integer through the internal call. Keep the original store and its checks. | Every normal return proves the same final field and width. The load uses the same address and memory, with no possible intervening write. |
| Repeated tests of the same integer tag survive compilation | Track the tested value and known integer bits along each branch. Simplify only a test already decided on every incoming path. | The expression is pure, the value is unchanged, and the eliminated test cannot trap. |
| Indirect dispatch appears expensive | Split table lookup, signature checks and target selection from the inlined callee work in the profile. | Only investigate a dispatch change if the dispatch itself is significant. [Outlining targets](EXPERIMENTS.md#other-ways-to-change-the-generated-code) reduced dispatcher counts while increasing total work. |

## 3. Expand the intermediate representation only when needed

Keep the current accumulator for the latest operand and the existing expression nodes for code emission. A direct-call trial can use per-parameter facts alone. [The previous register pass](EXPERIMENTS.md#how-much-code-changed) removed 2,368 copies without a repeatable improvement in whole checks. A new analysis should target a specific remaining machine-code cost.

If the memory or branch trial needs values across blocks, build a temporary table of typed value IDs for eligible functions using the [existing control-flow graph](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/converter/structure.blood). Give each assignment a new identity. Retain a fact at a join only if every predecessor agrees, including loop back edges. Resolve ambiguous cases to unknown. Measure analysis cost before extending it to more functions.

For the memory trial, begin with a single private 32-bit memory. Preserve Wasm address wrapping, memory offsets, trap order and observable bytes. Reject unknown aliases, partial writes, memory growth, host callbacks, atomics, shared memory and exception paths. Leave allocator behavior and all bounds checks intact.

## 4. Decide using full checks

Run all large builds, benchmarks and test suites in GitHub Actions. Use Blood for the converter and harness. Use `./harness.sh` in wasm2blood and `./blood-tsrs` in this repository. Keep translated sources, executables and profiles containing program code on the runner.

| Step | Evidence required |
|---|---|
| Establish variation | Build and train two copies from identical generated sources. Record compiler, Wasm digest, CPU model, training data and binary hashes. The [previous controls](EXPERIMENTS.md#checker-comparisons) differed by 0.33% on ARM64 and 0.49% on x64. Recheck variation on the actual runners. |
| Compare one change | Use the same published `@tsrs/wasm@7.1.0`, Blood release, ThinLTO settings and TypeScript 5.9.3 training data. Pin one logical CPU with one worker. Run current, candidate and native tsrs in all six orders over 36 rounds with `TSRS_FAST=0`. Keep profiling separate. |
| Check real workloads | Use date-fns and its locales index for diagnosis. Reserve jsonc-parser and TSDoc for confirmation. Report each median and the geometric mean of the four candidate/current ratios. Record peak RSS and whole-process instructions using ARM64 user counters and separate x64 Cachegrind runs. Repeat independently on each architecture. |
| Check correctness | Compare diagnostics, files and exit status. Test conflicting call sites, reassigned parameters, noncommutative arguments, trapping arguments, indirect references and branch joins. For memory changes include aliasing, overlapping byte ranges and end-of-memory traps. Verify deterministic output across worker counts, the official suite, WASI, random modules against Wasmtime and the existing KPI checks. |
| Check for tradeoffs | Repeat with `--noCheck` and `TSRS_FAST=1`. Check the SIMD build, independent parallel checks, translation time, compiler time, allocations, executable size and peak memory. Keep the native, Cargo, Wasmer and Wasmtime comparisons in their separate suites. |

**Merge only a repeatable improvement in both full-check time and instructions.** Require the effect to stand out from the identical-source controls on both architectures. Treat a mixed or inconclusive result as an experiment. Keep the [existing KPI definitions](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/harness/blood/kpi.blood) unchanged, including the time and peak-memory requirements against both wasm2go modes. Record the result, including rejected ideas, before selecting the next trial.
