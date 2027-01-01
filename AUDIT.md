# Copies in the generated tsrs checker

**We found redundant memory traffic in the parser and the guest’s file-handling code.** In the full date-fns trace, 17,906 scanner checkpoints were completely overwritten before a read. All 848,380 bytes of file and metadata replies had first been zero-filled. The translator preserved the number of scalar loads, scalar stores and bulk copies in every function.

The two busiest fixed-size bulk transfers save and restore scanner state. Each requests **36 bytes**. The current helper reads and writes **48 bytes** in overlapping windows. We [tested a 36-byte implementation](#what-happened-when-we-removed-the-overlap) at these two sites. It reduced instructions slightly but gave no repeatable time saving across CPUs.

For [ordinary Cargo release versus blood-tsrs](#why-the-checker-takes-longer), the main discrepancy is the volume of work. On date-fns, Blood executed 49% more instructions on ARM64 and 52% more on x64. The bulk-copy helper accounted for about 2% of each Blood run’s instructions. Address calculations, arithmetic, register moves, control flow and system CPU time also deserve attention.

We reviewed [blood-tsrs b1e184b](https://github.com/kazhiramatsu/blood-tsrs/tree/b1e184b), [wasm2blood 38b3da0](https://github.com/kazhiramatsu/wasm2blood/tree/38b3da0) and the published `@tsrs/wasm@7.1.0`. The reference is the [ordinary GNU Cargo release of the same upstream revision](https://github.com/kazhiramatsu/blood-tsrs/blob/b1e184b/harness/blood/native.blood#L19-L42), without PGO or BOLT. The standard Blood executable uses release mode, ThinLTO and profile training on TypeScript declarations. Each timed process used one worker and `TSRS_FAST=0`. All large builds, checks and measurements ran in GitHub Actions. The generated workspaces and binaries stayed on the runners.

## Where the copies come from

We [matched counts by function](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53142731933/job/164563940375) between the Wasm disassembly and the 74 generated `code_*.blood` files. There were 8,661 function bodies. No function gained or lost a site in any of the three columns.

| Static operation | Wasm | Generated Blood |
|---|---:|---:|
| Scalar load | 192,961 | 192,961 |
| Scalar store | 110,864 | 110,864 |
| Bulk copy | 2,914 | 2,914 |

Of the bulk copies, 1,282 have literal lengths. The [source review](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53140095227/job/164555661448) also found 72,035 occurrences of `move pass(...)` and no explicit `.clone()`, `.to_vec()`, `copy_from` or `copy_within` calls inside the translated function bodies. [`pass` and `own`](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/runtime/memory.blood#L3-L14) hand off the same slice. Its address and length can cost registers and stack slots. The payload stays in place. These counts exclude helpers, initialization and host code.

Two examples from `code_60.blood` follow. Both original Wasm sites have `i32.const 36` followed by `memory.copy`.

| Source location | Generated expression | date-fns executions |
|---|---|---:|
| 8925, x7120 | `copy(mut m, (v0 + 52i32), (v1 + 28i32), 36i32)` | 56,386 |
| 9150, x7124 | `copy(mut m, (v0 + 28i32), (v1 + 52i32), 36i32)` | 38,472 |

The [function map](https://github.com/kazhiramatsu/wasm2blood/actions/runs/52910904665) identifies [`Parser::mark` and `rewind_keeping_nodes`](https://github.com/oxc-project/tsrs/blob/a65767fabed748f84e7293abfa4c853a02f560be/crates/tsrs_parser/src/parser_1.rs#L667-L711). Lookahead needs a checkpoint to restore the parser after speculative parsing. The [scanner state](https://github.com/oxc-project/tsrs/blob/a65767fabed748f84e7293abfa4c853a02f560be/crates/tsrs_scanner/src/scanner.rs#L329-L339) holds positions, token information and a string reference. Saving this structure does not duplicate the complete source file. Function numbers and shard lines identify this Wasm build only.

An apparent copy in the hot identifier parser, `st64(mut m, v1, 16, ld64(m, v1, 8))` at line 11687, matches Wasm’s `i64.load offset=8` and `i64.store offset=16`. That specific site had **zero executions** across our inputs. By contrast, `Scanner::scan` (x2389, `code_14.blood` line 2066) executed `st32(mut m, v0, 40, ld32(m, v0, 36))` 262,001 times on date-fns.

## Bytes requested and bytes touched

The [untimed transfer trace](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53140927917/job/164558274543) counts all bulk copies and 18,658 sites with an integer store whose entire value is a single load of matching width. We call these *field transfers*. Transfers through temporary variables, vector instructions introduced by the compiler, host copies and machine-stack spills are outside this second category. The probes compare the preexisting destination with the source before each move.

| Full check | Bulk calls | Requested bytes | Repeated bytes on each side | Field transfers | Field bytes |
|---|---:|---:|---:|---:|---:|
| jsonc | 28,335 | 883,934 | 240,269 | 303,517 | 1,459,381 |
| tsdoc | 52,160 | 1,763,443 | 407,907 | 600,630 | 3,117,178 |
| date-fns | 260,595 | 9,464,613 | 2,086,662 | 2,097,188 | 10,153,209 |
| locales | 410,890 | 15,214,915 | 3,007,656 | 4,076,348 | 21,774,189 |

[`copy_all`](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/runtime/memory32.blood#L17-L76) keeps head and tail accesses inside the requested range and preserves overlapping moves. For a forward 36-byte copy it covers bytes 0–15, 16–31 and 20–35. Bytes 20–31 are read twice and written twice. The destination still spans exactly 36 bytes. For lengths 4 and 8, the two accesses have identical starting addresses. Repeated bytes above are calculated from the helper’s access pattern for each observed length. They do not measure traffic to DRAM.

| Length on date-fns | Calls | Repeated bytes read | Repeated bytes written |
|---|---:|---:|---:|
| 4 | 32,582 | 130,328 | 130,328 |
| 8 | 18,864 | 150,912 | 150,912 |
| 36 | 104,796 | 1,257,552 | 1,257,552 |

On date-fns, no bulk move had length zero or identical addresses. Source and destination overlapped in 188 calls. For 17,043 calls the two distinct regions already held equal bytes (908,227 bytes). Equality can depend on the input and the allocator. A check for equality adds reads, and the Wasm bounds and trap rules still apply. For field transfers the trace found 330 same-address cases (1,324 bytes) and 865,537 equal-value cases at distinct addresses (3,676,995 bytes).

## Which destinations were read?

A [second, untimed build](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53142731711/job/164563939588) tagged each destination byte. Its first observed use was a load, another transfer’s source, or an overwrite. We treated the source as read before the destination was overwritten, including for overlapping moves. We stopped tracking across the app’s input write and the 17 WASI import wrappers. Bytes still pending at a boundary or exit are unknown. The two filesystem imports were tracked explicitly. For each site the [harness](https://github.com/kazhiramatsu/blood-tsrs/blob/4e44677/harness/blood/lifetime.blood) checked that every destination byte fell into exactly one category.

Here **unread** means that every byte of a nonempty transfer was overwritten before any observed read. These are observed Wasm-level writes in a particular run. Removing one would still require proving safety on every reachable path, including aliases, traps and host calls. Some stores can already disappear in the native compiler.

| date-fns operation | Transfers | Bytes requested | Fully unread transfers | Bytes in those transfers | Unknown bytes |
|---|---:|---:|---:|---:|---:|
| Bulk copy | 260,593 | 9,464,557 | 26,565 | 945,748 | 827,984 |
| Same-width field transfer | 2,097,181 | 10,153,157 | 432,667 | 1,949,509 | 449,617 |
| Zero fill | 13,043 | 2,708,808 | 3,996 | 1,415,986 | 101,609 |
| File payload | 309 | 833,213 | 0 | 0 | 0 |
| Metadata reply | 586 | 15,167 | 0 | 0 | 0 |

The payload trace and the lifetime trace are separate runs. Their totals vary slightly. The table uses only the latter. Repeated accesses inside the helper and overwritten guest writes measure different things, so we do not add their byte counts.

### Hot sites

- **Scanner checkpoints.** Of 56,386 saves, 38,472 were first consumed in full by a matching restore. Another 17,906 were completely overwritten before a read (644,616 bytes). The remaining eight were mixed or unresolved. None of the 38,472 restores was completely unread. Two 4-byte fields in the same checkpoint (`code_60.blood` lines 8923–8924) were each overwritten unread 50,884 times. The outcome of speculative parsing determines whether rollback is necessary.
- **Package metadata.** In [`ExportsOrImports::from_json`](https://github.com/oxc-project/tsrs/blob/a65767fabed748f84e7293abfa4c853a02f560be/crates/tsrs_module/src/packagejson/exportsorimports.rs#L20-L34), x6913, a [branch writes −1 at offset 136 and copies 36 bytes from offset 180](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53144092428/job/164568230394) to the slot at `(base + 136) | 4`. In `code_58.blood` line 1861, 5,179 of 5,181 copies were entirely overwritten unread (186,444 bytes). The last 72 bytes are unknown. Another branch writes a different tag and payload. A blanket deletion would require information beyond this observation.
- **Token position.** The [4-byte transfer in x2389](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53142731933/job/164563940375) was overwritten unread 44,813 times. Most executions did feed later work. In the checker’s [x2577](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53143692114/job/164566952517), 12,529 of 12,667 copies from offset 192 to 176 were entirely overwritten unread.

The scanner result persisted across the input set.

| Input | 36-byte saves | First consumed by restore | Fully unread saves |
|---|---:|---:|---:|
| jsonc | 8,708 | 5,129 | 3,579 |
| tsdoc | 12,487 | 7,332 | 5,153 |
| date-fns | 56,386 | 38,472 | 17,906 |
| locales | 59,370 | 41,465 | 17,903 |


### Immediate overwrites and self stores

A conservative [source scan](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53144698855/job/164570116054) used simple addresses and fixed widths of 1 to 64 bytes. It accepted only consecutive stores into the original destination range with the same base and a local or literal value. Of 743 eligible bulk sites and 18,230 eligible field transfers, none had even a partial overwrite under this [rule](https://github.com/kazhiramatsu/blood-tsrs/blob/4060b4b/harness/blood/overwrite.blood). This narrow result leaves cases with intervening control flow or aliases open.

Twelve field transfers read and wrote the same address. One example is `st32(mut m, v3, 48, ld32(m, v3, 48))` in `code_31.blood` line 7901. It ran 320 times on date-fns. All observed self transfers together cover only 1,324 bytes. Whether these stores survive native optimization remains untested.

## File, command and startup data

The [host](https://github.com/kazhiramatsu/blood-tsrs/blob/b1e184b/host/imports.blood#L109-L135) stages an owned buffer. On the Linux fast path Blood’s `Bytes.into_vec()` transfers ownership of the buffer. The pinned Blood 0.0.28 distribution documents this behavior and the copying UTF-8 conversion in `.tools/blood/share/guide/bytes.md`. The [guest ABI](https://github.com/oxc-project/tsrs/blob/a65767fabed748f84e7293abfa4c853a02f560be/crates/tsrs_wasm/src/host.rs#L58-L82) asks for a length first and supplies a destination afterward. The host copies each staged result once via `fs_take`. For ordinary UTF-8, [tsrs can reuse the returned allocation](https://github.com/oxc-project/tsrs/blob/a65767fabed748f84e7293abfa4c853a02f560be/crates/tsrs_vfs/src/internal/internal.rs#L201-L231).

| Full check | Nonempty files | File bytes | All staged replies | Reply bytes including metadata | Repeated read paths |
|---|---:|---:|---:|---:|---:|
| jsonc | 7 | 68,253 | 17 | 68,515 | 0 |
| tsdoc | 59 | 362,879 | 127 | 364,650 | 0 |
| date-fns | 309 | 833,213 | 895 | 848,380 | 0 |
| locales | 543 | 1,406,646 | 1,724 | 1,437,106 | 0 |

**All 848,380 reply bytes on date-fns were zero-filled and then overwritten by the host before any intervening read.** The [guest creates a zero-initialized vector](https://github.com/oxc-project/tsrs/blob/a65767fabed748f84e7293abfa4c853a02f560be/crates/tsrs_wasm/src/host.rs#L65-L78) before `fs_take`. The [zero-fill trace](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53142731711/job/164563939588) confirmed that every reply byte followed this pattern on all four inputs. These writes are part of the zero-fill row above. All file and metadata bytes received from the host were subsequently read. A change to initialization needs an explicit guarantee that the host always initializes the complete destination, including error paths. General-purpose lowering cannot assume that for an arbitrary import.

On each input, no traced transfer copied an entire file from the same guest address with matching contents before the next file arrived. This check can miss later, split or transformed copies. For date-fns the [command](https://github.com/kazhiramatsu/blood-tsrs/blob/b1e184b/host/app/main.blood#L3-L21) occupied 255 bytes. The 1,181 file system requests passed 124,791 bytes of paths through `from_utf8_slice`, which validates and copies the path. Path splitting, directory lookup and caching can add string copies. The successful checks had no diagnostics to replay.

Each fresh instance also initializes data. The generated [data segments](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/converter/output.blood#L1259-L1306) contain 4,064,060 bytes copied from literals and 905,735 bytes decoded by [`unpack`](https://github.com/kazhiramatsu/wasm2blood/blob/38b3da0/runtime/memory.blood#L185-L204). Its vector loop advances 12 bytes after a 16-byte store, giving 299,388 bytes of overlapping stores by construction. These initialization counts are separate from guest instructions and host replies.

## Why the checker takes longer

[36 interleaved rounds per input](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53140532758) measured the shipping configurations with no copy probes. Both CPUs supplied user instructions and cycles. The [wrapper](https://github.com/kazhiramatsu/blood-tsrs/blob/a3f1d74/harness/programs/usage.c) counts its short launch and wait path as well as the child. [Child CPU time and minor faults](https://man7.org/linux/man-pages/man2/getrusage.2.html) come from `wait4`. For each run, CPI is user cycles divided by instructions from the [same counter group](https://man7.org/linux/man-pages/man2/perf_event_open.2.html). All 36 samples in each row had at least 99% counter coverage.

| CPU | Full check | Cargo ms | Blood ms | Time ratio | Instruction ratio | CPI ratio | Cycle ratio |
|---|---|---:|---:|---:|---:|---:|---:|
| [ARM64 V3](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53140532758/job/164557037772) | jsonc | 7.801 | 9.845 | 1.262 | 1.478 | 0.856 | 1.266 |
| | tsdoc | 15.573 | 20.133 | 1.293 | 1.484 | 0.861 | 1.278 |
| | date-fns | 40.778 | 53.933 | 1.323 | 1.488 | 0.871 | 1.295 |
| | locales | 81.581 | 110.174 | 1.351 | 1.491 | 0.882 | 1.315 |
| [x64 Xeon 6975P-C](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53140532758/job/164557038125) | jsonc | 10.608 | 14.201 | 1.339 | 1.490 | 0.913 | 1.360 |
| | tsdoc | 20.202 | 26.676 | 1.320 | 1.507 | 0.888 | 1.337 |
| | date-fns | 49.073 | 64.873 | 1.322 | 1.524 | 0.864 | 1.317 |
| | locales | 106.179 | 143.368 | 1.350 | 1.517 | 0.887 | 1.346 |

Ratios are Blood divided by Cargo. The ordinary [KPI run for b1e184b](https://github.com/kazhiramatsu/blood-tsrs/blob/433526e/KPI.md) also found full-check time ratios of 1.303 on ARM64 and 1.317 on x64 across the four inputs. Compare binaries within one job because runner models and clock speeds vary.

For date-fns, **Blood retires more instructions while averaging fewer cycles per instruction**. The instruction count rises from 336.006 to 499.834 million on ARM64 and from 362.756 to 552.721 million on x64. The gap persists with `--noCheck` (1.485× and 1.518×), so a large part of it is already present in the front end.

| date-fns | User ms | System ms | Median residual ms | Minor faults | User CPI |
|---|---:|---:|---:|---:|---:|
| ARM64 Cargo | 34.227 | 6.615 | 0.161 | 2,718.5 | 0.3193 |
| ARM64 Blood | 43.341 | 10.082 | 0.245 | 5,307 | 0.2781 |
| x64 Cargo | 41.303 | 7.971 | 0.241 | 2,726 | 0.4368 |
| x64 Blood | 54.377 | 11.087 | 0.327 | 5,342.5 | 0.3775 |

Residual means wall time minus the two child CPU times in the same round. The columns are independent medians, so their differences need not sum to the wall-time difference. The extra system time is measurable on both hosts. Minor faults include first touches and file-backed pages. Their counts alone cannot assign a duration or establish which allocation caused them.

### Instructions that reached the CPU

The same [ARM64](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53140532758/job/164557037772) and [x64](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53140532758/job/164557038125) jobs ran Callgrind separately from timing. We joined self counts at instruction addresses to the disassembly. Selected categories below are in millions for date-fns. Values for references cover the whole process. Opcode rows cover the main executable. The release binaries in this run strip function names, so only the aggregate results are used here.

| Selected category | ARM Cargo | ARM Blood | x64 Cargo | x64 Blood |
|---|---:|---:|---:|---:|
| Data read references | 91.18 | 120.10 | 86.48 | 127.26 |
| Data write references | 58.54 | 85.51 | 55.64 | 89.78 |
| Register moves | 30.07 | 47.05 | 37.39 | 69.25 |
| Constant moves | 17.18 | 42.78 | 12.18 | 22.06 |
| Compare and test | 30.03 | 46.13 | 38.71 | 52.97 |
| Conditional branch | 50.34 | 69.75 | 50.25 | 70.26 |
| Integer arithmetic and logic | 61.70 | 111.79 | 52.98 | 83.77 |

The extra work spans memory operations, register setup, arithmetic and control flow. Data references include spill slots and ordinary field accesses. A register move alone copies no heap payload. These are instruction counts and simulated references. They cannot tell us how long one type of instruction stalls the CPU.

### Which copies survive compilation?

A separate [symbolized run](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53141905503) retained function names. The table covers `copy_all` on date-fns. We multiplied the executed memory instructions in its body by their decoded operand widths, excluding stack handling. All counted data operands had known widths. The two runs use different input-directory paths from the untimed trace, so the exact totals need not coincide.

| CPU | Entries | Bytes loaded | Bytes stored | Self instructions | Process instructions | Share |
|---|---:|---:|---:|---:|---:|---:|
| [Arm Neoverse N2](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53141905503/job/164561395577) | 260,808 | 11,544,219 | 11,544,219 | 10,434,053 | 499,376,484 | 2.09% |
| [Xeon 6975P-C](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53141905503/job/164561395293) | 260,840 | 11,545,387 | 11,545,387 | 10,697,071 | 553,570,548 | 1.93% |

This share excludes callers, inlined field transfers, host code and data initialization. Instruction share cannot be converted directly to time saved.

The [system call trace](https://github.com/kazhiramatsu/blood-tsrs/blob/02e79c2/harness/blood/io_trace.blood) counted 837 `openat` calls and 837 closes for Blood on each CPU. Cargo had 378 opens including `open` and `openat`, and 378 closes. Blood’s [host](https://github.com/kazhiramatsu/blood-tsrs/blob/b1e184b/host/imports.blood#L77-L129) opens bounded sets of directory handles as well as files. Cargo reads its standard libraries from disk, while the Wasm input includes bundled declarations. On ARM64, the 618 Blood `pread64` calls returned 833,213 bytes in total, matching the file payload. More file calls do not imply duplicate payload reads.

### Arguments and inlining

On date-fns, `Binder::declare_symbol_ex` (x2157) ran 36,778 times in each checker. Both trailing arguments were zero at every observed guest entry. The [static site count](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53142731933/job/164563940375) gives 22 of 24 literal zeros for `p6` and 23 of 24 for `p7`. Neither argument can be globally replaced from that evidence. ARM64 disassembly shows zero stores on the CPU stack near some of the call sites. Weighting up to eight preceding instructions by call frequency and stopping at control transfers gives 73,796 zero-store occurrences. This is a proximity estimate. It can include unrelated stores or miss earlier argument setup. It establishes no duplication of the guest payload.


The [separate Callgrind run](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53144038848) measured the instructions attributed to incoming calls, including the work done in callees. On [x64](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53144038848/job/164568057976) the entry counts matched for the following functions.

| Function | Entries per checker | Cargo self, M | Blood self, M | Cargo incl. callees, M | Blood incl. callees, M |
|---|---:|---:|---:|---:|---:|
| Binder, x2157 | 36,778 | 4.173 | 26.848 | 28.912 | 29.797 |
| Identifier parser, x7160 | 66,215 | 10.797 | 11.986 | 12.863 | 16.970 |
| Package metadata, x6913 | 5,182 | 1.431 | 1.473 | 5.452 | 11.683 |

The binder made 249,392 outgoing calls in Cargo and 29,229 in Blood. The apparent self-cost gap shrinks to about 3% when counting the callees. The inclusive totals can overlap across functions. Compare each row separately. On [ARM64](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53144038848/job/164568057585), grouping symbols also included suffixed call contexts such as `'2`. Binder entries differed (87,439 vs 226,787), so we did not use the ARM64 inclusive ratios. The `balanced` check verifies the sum of the costs within each group. It cannot establish equivalent groups across binaries.

## What happened when we removed the overlap?

We tested [one exact-width transfer](https://github.com/kazhiramatsu/blood-tsrs/blob/d6a0bd0/harness/blood/window.blood) at the two [scanner checkpoint sites](https://github.com/kazhiramatsu/blood-tsrs/blob/d6a0bd0/harness/blood/trial.blood#L3-L24) only. The inline helper reads two 16-byte vectors and one 4-byte word before writing any data. This removes the 12 repeated bytes in each direction and changes call overhead and code layout. The test isolates this implementation at two sites. It cannot separate those three effects.

The [CI run](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53142475942) checked all destination offsets for six aligned and unaligned source offsets in a 116-byte buffer, including overlap both ways, self-copy and the last valid byte. The two checkers started from identical generated packages. Each was trained separately on the same declaration file. We matched file lists, diagnostics and exit status to Cargo. We then rotated Cargo, stock and trial through all six orders for 72 rounds per task on one CPU. ARM64 used retired user instructions and x64 used separate Cachegrind runs.

| CPU | date-fns stock → trial | Four-input time ratio | Instruction ratio | Peak RSS ratio | `--noCheck` time ratio |
|---|---|---:|---:|---:|---:|
| [Neoverse V3](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53142475942/job/164563139075) | 55.030 → 54.994 ms | 0.998819 | 0.995054 | 0.997573 | 1.002173 |
| [EPYC 9V45](https://github.com/kazhiramatsu/blood-tsrs/actions/runs/53142475942/job/164563138762) | 66.313 → 66.430 ms | 1.012446 | 0.998430 | 0.997086 | 1.026564 |

Ratios are geometric means of trial divided by stock. For date-fns the candidate was faster in only five of the twelve balanced blocks on each architecture. The full suite moved by −0.12% on ARM64 and +1.24% on x64. We [reverted the experiment](https://github.com/kazhiramatsu/blood-tsrs/commit/00bfcebec3ccf677418c9c8f0bbd39a62b3bf896). Its final Git tree matches b1e184b. No special cases for tsrs functions were added to the converter.

## Reproducing the audit

All diagnostic commands are scoped to their investigation commits and Linux GitHub Actions. Follow the linked workflows for the pinned tools and environment. Use the GitHub Actions job for all checker builds and measurements.

| Question | Workflow and command | Evidence |
|---|---|---|
| Does lowering add accesses? | [Source inspection](https://github.com/kazhiramatsu/blood-tsrs/blob/4e44677/.github/workflows/source.yml), `inspect-source` | Per-function totals and selected expressions in the job log |
| Which byte ranges are transferred? | [Payload trace](https://github.com/kazhiramatsu/blood-tsrs/blob/075e804/.github/workflows/transfers.yml), `trace-copies` | `transfers` with `summary.tsv`, `host.tsv`, `initialization.tsv`, sites and length buckets |
| Which bytes are observed? | [Lifetime trace](https://github.com/kazhiramatsu/blood-tsrs/blob/4e44677/.github/workflows/lifetime.yml), `trace-lifetime` | `lifetime` with per-site first uses, control counts and group totals |
| How much CPU and system time? | [Regular binaries](https://github.com/kazhiramatsu/blood-tsrs/blob/a3f1d74/.github/workflows/cycles.yml), `diagnose` | `cycles-ARM64` and `cycles-X64` with `cycles.md`, `counters.tsv` and `times.tsv` |
| Which instructions and file calls? | [Symbolized binaries](https://github.com/kazhiramatsu/blood-tsrs/blob/02e79c2/.github/workflows/cycles.yml), `diagnose` | Separate disassembly, Callgrind and syscall summaries |
| Do calls cover comparable work? | [Call graph](https://github.com/kazhiramatsu/blood-tsrs/blob/16fd8d8/.github/workflows/calls.yml), `attribute-calls` | `calls-ARM64` and `calls-X64` with `summary.tsv` and `edges.tsv` |
| Do immediate stores cover a transfer? | [Overwrite scan](https://github.com/kazhiramatsu/blood-tsrs/blob/4060b4b/.github/workflows/source.yml), `inspect-source` | `overwrite bulk` and `overwrite field` in the job log |
| Does an exact-width move help? | [Two-site experiment](https://github.com/kazhiramatsu/blood-tsrs/blob/d6a0bd0/.github/workflows/window.yml), `window-trial` | `window-ARM64` and `window-X64` with `result.md` and samples |

The probes check clean diagnostics, exit status and normalized file lists against tsrs before accepting results. The clock measurements run without the probes. The [next experiment plan](PLAN.md) keeps candidate changes separate from the published checker.
