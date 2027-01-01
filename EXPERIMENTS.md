# Generating Blood from tsrs 7.1.0

[Plan for the next single-threaded checker experiments](PLAN.md)

**Keeping the top Wasm operand in a local accumulator cut translation time by 2.4–4.1%.** The [implementation](https://github.com/kazhiramatsu/wasm2blood/blob/eaf281e/converter/lower.blood#L757-L805) leaves generated files byte-for-byte identical. TypeScript checking therefore sees the same code.

Two further ideas changed the generated code. Load reuse applied to about one in a thousand of the integer loads that used a simple base address. Removing register copies saved 54 KB of source. Neither consistently reduced the checker's elapsed time and instruction count. The [regular build](https://github.com/kazhiramatsu/blood-tsrs/tree/main) uses the converter pinned in [tools.blood](https://github.com/kazhiramatsu/blood-tsrs/blob/main/harness/blood/tools.blood). The experimental analyses remain on separate branches.

## Where an accumulator fits

[Ignition](https://v8.dev/blog/ignition-interpreter) uses an implicit accumulator and virtual registers for JavaScript bytecode. Its [register optimizer](https://github.com/v8/v8/blob/main/src/interpreter/bytecode-register-optimizer.h) removes unnecessary transfers. [Maglev](https://v8.dev/blog/maglev) tracks register contents as values in an SSA graph. V8's [Liftoff](https://v8.dev/blog/liftoff) uses a virtual operand stack when compiling Wasm.

[wasm2blood already simulates the Wasm stack while translating](https://github.com/kazhiramatsu/wasm2blood/blob/2bf1774/converter/lower.blood#L3-L20). A pending stack value is usually a reference to an expression. The translator saves some values in temporary slots, for example across operations that could change them, when paths join, or when an expression grows too deep.

For a chain of integer additions such as `a + b + c`, the accumulator can name both successive results. In `(a + b) * (c + d)` the left sum has to survive while the right sum is computed. Here is a possible representation for pure local operands. The instructions illustrate the data flow.

```text
Ldar a        acc = a
Add b         acc = a + b
Star t        t = acc
Ldar c        acc = c
Add d         acc = c + d
Mul t         acc = t * acc
```

## Using the accumulator while reading Wasm

These runs measure only the cost of converting the published tsrs Wasm to Blood source. The [first implementation](https://github.com/kazhiramatsu/blood-tsrs/blob/61c7387/harness/translator.diff) writes the result into one of the input positions on the operand stack. The [second](https://github.com/kazhiramatsu/blood-tsrs/blob/6df2401/harness/translator.diff) keeps a pending operand across scalar arithmetic and loads. It restores the stack before other instructions and preserves immediate spills for shared memory reads and deep expressions.

The first three experiments compare against the original pinned translator. The [direct assignment experiment](https://github.com/kazhiramatsu/blood-tsrs/blob/1ba49b2/harness/translator.diff) uses the cached version as its baseline. It tries consuming a pending value directly at a local write.

Each experiment uses one thread on a pinned logical CPU and 36 alternating rounds per converter. Times and peak RSS are medians. Ratios are candidate divided by baseline. ARM64 uses retired user instructions and x64 uses separate Cachegrind runs. N2 indicates Arm Neoverse N2, 6975P-C indicates Intel Xeon, and the remaining rows use AMD EPYC. The [harness](https://github.com/kazhiramatsu/blood-tsrs/blob/61c7387/harness/blood/profile_policy.blood) compares every generated file byte for byte before and after timing. Identical output means the change has no effect on the code that checks TypeScript.

| Implementation | CPU | Baseline ms | Candidate ms | Time ratio | Instruction ratio | Peak RSS ratio | Faster rounds |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| [Reuse stack entry](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53129811925) | N2 | 207.25 | 207.94 | 1.00332 | 1.00101 | 0.99704 | 0/36 |
| [Reuse stack entry](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53129811925) | 9V45 | 158.38 | 157.68 | 0.99561 | 1.00137 | 1.00161 | 22/36 |
| [Cache top operand](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53130061214) | N2 | 207.61 | 199.11 | 0.95906 | 0.96312 | 1.00000 | 36/36 |
| [Cache top operand](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53130061214) | 6975P-C | 190.77 | 186.22 | 0.97619 | 0.95960 | 1.00018 | 34/36 |
| [Cache top operand again](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53131291870) | N2 | 208.39 | 200.14 | 0.96042 | 0.96312 | 1.00000 | 36/36 |
| [Cache top operand again](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53131291870) | 7763 | 249.91 | 241.10 | 0.96473 | 0.95960 | 1.00018 | 35/36 |
| [Direct assignment](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53131490922) | N2 | 200.48 | 200.79 | 1.00157 | 0.99416 | 1.00000 | 15/36 |
| [Direct assignment](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53131490922) | 9V74 | 208.07 | 209.20 | 1.00540 | 0.99516 | 0.99911 | 12/36 |

### Output parity and other inputs

The [output comparison](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53132757924) ran [f36c7c4](https://github.com/kazhiramatsu/wasm2blood/tree/f36c7c4) with one thread and [eaf281e](https://github.com/kazhiramatsu/wasm2blood/tree/eaf281e) with two or three. On both [x64](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53132757924/job/164532773790) and [ARM64](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53132757924/job/164532774068), files, diagnostics and exit codes matched for 10,272 modules per CPU. The inputs included the official tests, 240 random modules (seed 710) and 4,000 damaged modules. Intact modules were tried with five sets of flags, including strict mode, forced restructuring and state machines.

On ARM64 both converters then used `-j 1` and the same logical CPU. After two warmup pairs, the harness alternated the order for 36 more pairs. The table gives medians. It verified the output directories again after timing.

| Input | Time (ms) | Million instructions | Peak RSS (MB) | Faster rounds |
| --- | ---: | ---: | ---: | ---: |
| SQLite | 30.79 → 29.63 | 242.43 → 234.42 | 6.24 → 6.24 | 36/36 |
| esbuild | 457.35 → 441.17 | 4,453.31 → 4,367.04 | 39.01 → 39.01 | 35/36 |

## Optimizing the generated code

Each experimental pass reads the existing per-function IR and control-flow graph, extracting just the operations it needs. Each basic block starts with a fresh accumulator. Virtual register relationships cross block boundaries. No interpreter loop or extra `acc` variable enters the generated Blood. All three analyses wait for information from loop back edges to stabilize before rewriting any values.

### Register transfers

The [register pass](https://github.com/kazhiramatsu/wasm2blood/blob/cc4fa06/converter/accumulator.blood) tracks copies of Wasm locals in the first 16 stack positions, keeping i32 and i64 distinct. It substitutes a local only if every incoming edge proves the same relationship. A backward liveness pass then removes dead copies. This pass keeps calls and loads even when a result is unused.

In [the test](https://github.com/kazhiramatsu/wasm2blood/blob/cc4fa06/harness/blood/move_tests.blood), a value of `v0` stays on the stack across an `if` that produces another operand. The pass changes `s0i32 + s1i32` to `v0 + s1i32` and removes `s0i32 = v0`. Writing to `v0` on just one arm would require keeping the old value. A loop that overwrites it also needs that copy.

### Reusing an integer load

The [load pass](https://github.com/kazhiramatsu/wasm2blood/blob/1051aa4/converter/accumulator.blood) records which registers still hold values read from linear memory.

```text
Load32 [p + 4]   acc holds the four bytes at offset 4
Star v           v holds the same field
Ldar x           acc holds another value
Store16 [p + 2]  write two bytes, ending just before the field
Load32 [p + 4]   use v
```

At a join the relationship can hold even when `p` differs across the paths. The [join test](https://github.com/kazhiramatsu/wasm2blood/blob/1051aa4/harness/blood/accumulator_tests.blood) exercises this case. A changed address, overlapping store, possible alias or call with unknown writes invalidates the relationship. A [second version](https://github.com/kazhiramatsu/blood-tsrs/blob/53d0929/harness/translator.diff) follows the call graph and preserves facts across calls proven free of memory writes.

Both load variants exclude shared mode, 64-bit memories, object heaps, exceptions and functions with fewer than two scalar loads. They keep up to 16 relationships per block and verify the register, load opcode, base and offset on every hit. A collision can lose a fact. All three passes skip functions over 65,536 nodes or 4,096 blocks.

### Checker comparisons

Each checker comparison uses the same npm Wasm (SHA-256 `7fe978aa6c8af729e6cf65372693ae385daffd872d0351d13fd0c130f611149f`) with [the original converter](https://github.com/kazhiramatsu/wasm2blood/tree/2bf1774) and a single alternative. The harness trains each Blood 0.0.28 build on the same TypeScript 5.9.3 declarations, then uses the resulting profile with ThinLTO. It validates file lists, diagnostics and exit status. It pins one logical CPU and runs the baseline, candidate and native tsrs in all six orders over 36 rounds per entry point, with `TSRS_FAST=0`.

Each value is the ratio of candidate to baseline. **Lower is better.** Each numeric cell reports the geometric mean of the four ratios of medians for jsonc-parser, TSDoc, date-fns and the date-fns locale index. Peak RSS uses the median process peak. Full runs check types. Front end runs add `--noCheck` and still include startup and file access. ARM64 (Neoverse N2 and V3) uses retired user instructions. x64 (AMD EPYC and Intel Xeon) uses separate Cachegrind runs for instruction ratios. Each pair shares one runner. CPU models and noise can differ across pairs. The number of decimal places matches the CI output and does not indicate measurement accuracy.

| Change | CPU | Full time | Instructions | Peak RSS | Front end time | Instructions | Peak RSS |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| [Identical source control](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53128709664) | N2 | 1.00332 | 0.99985 | 0.99748 | 0.99787 | 0.99955 | 0.98511 |
| [Identical source control](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53128709664) | 7763 | 1.00487 | 1.00072 | 0.99900 | 1.02595 | 1.00183 | 1.00196 |
| [Reuse integer loads](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53126588191) | N2 | 1.00377 | 1.00010 | 0.99833 | 1.01001 | 0.99987 | 1.00103 |
| [Reuse integer loads](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53126588191) | 9V45 | 1.00143 | 0.99892 | 0.99763 | 1.03113 | 0.99904 | 0.99877 |
| [Reuse across read-only calls](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53126959094) | N2 | 1.00578 | 0.99980 | 0.99944 | 1.00612 | 0.99939 | 0.98799 |
| [Reuse across read-only calls](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53126959094) | 6975P-C | 1.00429 | 0.99980 | 0.99935 | 1.00407 | 0.99992 | 1.00265 |
| [Coalesce register copies](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53128464184) | N2 | 0.99902 | 0.99998 | 0.99647 | 1.00423 | 0.99913 | 0.99683 |
| [Coalesce register copies](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53128464184) | 7763 | 0.99668 | 1.00059 | 0.99901 | 1.02199 | 1.00176 | 0.99597 |

The full checks of the identical-source control differed by 0.33% on N2 and 0.49% on EPYC 7763. The executable hashes and text sizes differed even though the two builds used identical generated sources and training data. The control measures a single pair, so these figures only illustrate the scale of variation in this run.

Removing copies changed the full-check instruction count by −0.002% on ARM64 and +0.059% on x64. The time differences were smaller than in the control and both front end measurements took longer. Reusing loads took longer on both CPUs. None of these passes showed a repeatable reduction in the work and time needed by the checker.

### How much code changed?

The [control run](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53128709664/job/164520100691) counted distinct IR nodes in 8,661 functions. All fit within the analysis limits. These are static counts, so a node in a hot loop counts once.

| Operation | Before | Changed |
| --- | ---: | ---: |
| Integer loads | 192,750 total, 157,094 with a simple base in scope | [150](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53126588191/job/164513463104) reused a register, [157](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53126959094/job/164514636723) with read-only call analysis |
| Integer slot assignments | 34,900 in scope, 8,168 simple copies | [2,368](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53128464184/job/164519337881) copies removed, 2,150 reads replaced |
| Blood source size | 38,486,627 bytes | 38,432,281 bytes after copy removal |

## Cost to the translator

The [wasm2blood CI](https://github.com/kazhiramatsu/wasm2blood/blob/f36c7c4/.github/workflows/ci.yml) also measured translation of the esbuild Wasm on one thread. The values below come from separate ARM64 runners. The [KPI harness](https://github.com/kazhiramatsu/wasm2blood/blob/f36c7c4/harness/blood/measure.blood#L10-L15) records the minimum of each metric across repeated translations. The allocation count comes from a separate instrumented translation. Use the paired comparisons above to judge small differences in speed.

| Converter | Time (ms) | Million instructions | Peak RSS (MB) | Allocations per function | Required KPIs passed |
| --- | ---: | ---: | ---: | ---: | ---: |
| [Before the change](https://github.com/kazhiramatsu/wasm2blood/actions/runs/53112403301) | 452.4 | 4453.0 | 38.99 | 0.2663 | 30/30 |
| [Reuse integer loads](https://github.com/kazhiramatsu/wasm2blood/actions/runs/53126751567) | 552.1 | 5272.7 | 41.37 | 0.2818 | 30/30 |
| [Coalesce register copies](https://github.com/kazhiramatsu/wasm2blood/actions/runs/53128484823) | 450.1 | 4453.8 | 39.00 | 0.2684 | 30/30 |
| [Cache top operand](https://github.com/kazhiramatsu/wasm2blood/actions/runs/53131266223) | 433.4 | 4366.7 | 39.00 | 0.2663 | 30/30 |

The [load reuse run](https://github.com/kazhiramatsu/wasm2blood/actions/runs/53126751567) passed the required checks. CI still rejected the rise in allocations per function relative to the previous measurement. The register optimization passed CI and used almost the same number of instructions to translate esbuild as the baseline. Its benefit to the checker was inconclusive. Only the accumulator used when reading Wasm had a clear benefit.

## How much work does the generated code do?

The [instruction profile](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53123382485) uses the same date-fns entry point and one logical CPU for each program. The Cargo release is an ordinary native build from the pinned tsrs sources. The native release is the binary shipped by the tsrs project. Each time is the median of 12 interleaved process runs, with file caches warm. The table uses retired user instructions on ARM64 and a separate Callgrind run on x64.

| CPU | Program | Median ms | Million instructions |
| --- | --- | ---: | ---: |
| Neoverse N2 | Native release | 52.488 | 275.99 |
| Neoverse N2 | Cargo release | 61.414 | 336.00 |
| Neoverse N2 | blood-tsrs | 83.051 | 499.56 |
| AMD EPYC 9V74 | Native release | 57.278 | 300.56 |
| AMD EPYC 9V74 | Cargo release | 67.676 | 364.30 |
| AMD EPYC 9V74 | blood-tsrs | 89.771 | 553.61 |

[The classifier](https://github.com/kazhiramatsu/blood-tsrs/blob/fbe971e/harness/blood/profile.blood) counts instructions executed inside the main executable. It excludes the costs of callees charged to each call site to avoid counting them twice, following the [Callgrind format](https://valgrind.org/docs/manual/cl-format.html). Whole-process counts also include shared libraries. In the x64 executable the Cargo build executed 6.26 million call instructions and blood-tsrs executed 4.99 million. The Blood build also executed 31.09 million more register moves and 34.29 million more comparisons and conditional branches combined. These are work counts. They do not measure the cycles a particular lowering costs. Some memory operands include an address calculation in a single instruction.

ARM64 had a similar pattern on the same input. In six separate counter runs, the medians were 84.49 million user branches for blood-tsrs and 70.26 million for Cargo. L1 data cache load misses were close at 1.21 and 1.22 million. The native comparison combines the effects of Rust to Wasm compilation, the Wasm representation, translation and native code generation. To isolate a change to wasm2blood we kept the Wasm bytes fixed.

## Other ways to change the generated code

These are the same [ratios of checker measurements](#checker-comparisons) for five other experiments. Lower ratios indicate less time, fewer instructions or less memory.

| Change | CPU | Full time | Instructions | Peak RSS | Front end time | Instructions | Peak RSS |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| [More inline copies](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53123868794) | N2 | 0.99423 | 0.98639 | 1.02951 | 1.00140 | 0.99951 | 0.99167 |
| [More inline copies](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53123868794) | 9V45 | 0.99815 | 0.98631 | 1.05485 | 1.00377 | 1.00062 | 1.04363 |
| [Fixed length via copy_within](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53125616055) | N2 | 1.01236 | 1.01653 | 1.02189 | 1.02174 | 1.02803 | 1.01634 |
| [Fixed length via copy_within](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53125616055) | 9V74 | 1.01860 | 1.01612 | 1.01680 | 1.03455 | 1.02940 | 1.01846 |
| [Fixed length via vectors](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53127837383) | V3 | 1.00520 | 0.99499 | 1.00107 | 1.00211 | 0.98968 | 1.01319 |
| [Fixed length via vectors](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53127837383) | 6975P-C | 1.00132 | 0.99736 | 0.99951 | 1.01955 | 0.99369 | 1.00429 |
| [Outline indirect targets](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53125838986) | N2 | 1.01798 | 1.00873 | 0.99928 | 1.01279 | 1.01693 | 1.01119 |
| [Outline indirect targets](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53125838986) | 7763 | 1.01441 | 1.01202 | 1.00166 | 1.02000 | 1.02375 | 1.00413 |
| [Minimum slice length](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53125999102) | N2 | 1.01159 | 0.98686 | 0.99314 | 0.99740 | 0.99009 | 0.99740 |
| [Minimum slice length](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53125999102) | 9V45 | 1.01202 | 1.01511 | 0.98879 | 0.98749 | 1.01521 | 0.99096 |

- Raising the [budget for repeated inlining](https://github.com/kazhiramatsu/blood-tsrs/blob/60e3bc1/harness/blood/profile_policy.blood) from 600 to 2,400 bytes increased forced inline annotations from 3,044 to 3,945. The executable's text grew by roughly a tenth. Full runs used fewer instructions and more peak memory, with a small change in time. The front end showed no consistent win.
- Replacing [short constant copies](https://github.com/kazhiramatsu/blood-tsrs/blob/0543213/harness/translator.diff) with `std.slice.copy_within` moved work into that helper. For example, the N2 date-fns check spent 4.28 million instructions there. The [vector version](https://github.com/kazhiramatsu/blood-tsrs/blob/fcba9ca/harness/translator.diff) reads two to four vectors before any store for copies of 17 through 64 bytes. This preserves overlap. In the date-fns check on the V3, the number of calls into `copy_all` fell from 261,000 to 147,000. The geometric mean of the full time ratios showed no improvement.
- [Outlining targets of large indirect calls](https://github.com/kazhiramatsu/blood-tsrs/blob/c61a357/harness/translator.diff) moved their bodies out of the dispatchers. In a separate x64 Callgrind pass over date-fns, instructions attributed to the dispatchers dropped from 64.97 to 21.21 million. The entire process grew from 553.61 to 561.42 million instructions. The original count included inlined callees.
- Changing the [slice length invariant](https://github.com/kazhiramatsu/blood-tsrs/blob/a26f650/harness/translator.diff) from exact equality to a lower bound removed 8.37 million loads of the length literal on x64. Other instructions rose, including 5.60 million more register moves. On ARM64 the instruction count went down but full checks still took longer.

## Reproducing the runs

The links in the tsrs timing tables open the Actions runs for the measured revisions. The job summaries contain the measurements. The `tsrs-profile-ARM64` and `tsrs-profile-X64` artifacts contain timings, instruction counts, runner details and build information. Generated packages and executables stay on the runner.

For a repeat, use the CI workflow at the linked revision on a temporary branch. The native comparison uses the original [profile commit](https://github.com/kazhiramatsu/blood-tsrs/tree/fbe971e). For a converter comparison, use the revision linked from the run and enable the `call_policy` workflow input. The workflow runs `./blood-tsrs build` and `./blood-tsrs profile --call-policy` on each architecture.

The translation-only branch [try/tsrs-lowering-710](https://github.com/kazhiramatsu/blood-tsrs/tree/c86e1a5) uses `./blood-tsrs setup` in place of the full build. Each diagnostic revision carries its own candidate. The [identical-source control](https://github.com/kazhiramatsu/blood-tsrs/tree/d8639ef) also counts the eligible IR nodes.

The [output comparison](https://github.com/kazhiramatsu/blood-tsrs/blob/c86e1a5/.github/workflows/compare.yml) has its own workflow and runs `./harness.sh compare-outputs` using the wasm2blood harness with a [diagnostic patch](https://github.com/kazhiramatsu/blood-tsrs/blob/c86e1a5/harness/compare.diff).
