# PMU Counters Available on Asahi Linux (Apple M1)

## Overview

The Apple M1 uses a **custom, non-architectural PMU** (Performance Monitoring Unit) that is
incompatible with the standard ARM PMUv3. The Linux kernel driver (`drivers/perf/apple_m1_cpu_pmu.c`,
authored by Marc Zyngier) provides support for these counters on Asahi Linux running on bare metal.

**Important**: These counters do **not** work in VMs, because Apple does not expose their
proprietary PMU to VM guests.

## Hardware Architecture

- **10 hardware counters** total (`PMC0`–`PMC9`)
- **PMC0**: Fixed — always counts **cycles**
- **PMC1**: Fixed — always counts **instructions retired**
- **PMC2–PMC9**: Configurable — can be programmed with any supported event ID
  - `PMESR0` configures events for counters 2–5
  - `PMESR1` configures events for counters 6–9
- Counter width: **48 bits** (bit 47 triggers PMI on M1; 64-bit on M2+)
- Not all configurable counters can count all events

## Big.LITTLE Considerations

The M1 is a **big.LITTLE** (heterogeneous) system with two core types, each with its own PMU:

| PMU Name | Core Type | Cores |
|---|---|---|
| `apple_firestorm_pmu` | Performance (big) | P-cores (typically cores 4–7 on M1) |
| `apple_icestorm_pmu` | Efficiency (LITTLE) | E-cores (typically cores 0–3 on M1) |

You **must** pin your workload to a specific core type and qualify counters with the PMU name.

## Using perf on Asahi Linux

### Basic Usage (cycles + instructions on P-core)

```bash
taskset -c 4 perf stat -e apple_firestorm_pmu/cycles/ -e apple_firestorm_pmu/instructions/ <command>
```

### Using Raw Event IDs

For events beyond cycles/instructions, specify the raw hex event ID:

```bash
# Example: L1D cache load miss (event 0xa3) on a Firestorm core
taskset -c 4 perf stat -e apple_firestorm_pmu/ra3/ <command>

# Example: Branch mispredictions (event 0xcb)
taskset -c 4 perf stat -e apple_firestorm_pmu/rcb/ <command>
```

### Event Filtering

The driver supports user/kernel space filtering:

```bash
# Count only user-space events
taskset -c 4 perf stat -e apple_firestorm_pmu/cycles/u <command>

# Count only kernel-space events
taskset -c 4 perf stat -e apple_firestorm_pmu/cycles/k <command>
```

## Complete Event List

The following events are defined in the Linux kernel driver and/or extracted from
Apple's macOS kpep database (`/usr/share/kpep/a14.plist`).

### Core/Pipeline Events

| Event Name | Hex ID | Description |
|---|---|---|
| `CORE_ACTIVE_CYCLE` | `0x02` | Active core cycles |
| `RETIRE_UOP` | `0x01` | Retired micro-operations |
| `SCHEDULE_UOP` | `0x52` | Issued/scheduled micro-operations |
| `INTERRUPT_PENDING` | `0x6c` | Cycles with pending interrupts |

### Instruction Counts

| Event Name | Hex ID | Description |
|---|---|---|
| `INST_ALL` | `0x8c` | All retired instructions |
| `INST_BRANCH` | `0x8d` | All branch instructions (incl. calls/returns) |
| `INST_BRANCH_CALL` | `0x8e` | Subroutine call instructions |
| `INST_BRANCH_RET` | `0x8f` | Subroutine return instructions |
| `INST_BRANCH_TAKEN` | `0x90` | Taken branches |
| `INST_BRANCH_INDIR` | `0x93` | Indirect branch instructions |
| `INST_BRANCH_COND` | `0x94` | Conditional branch instructions |
| `INST_INT_LD` | `0x95` | Integer load instructions |
| `INST_INT_ST` | `0x96` | Integer store instructions |
| `INST_INT_ALU` | `0x97` | Integer ALU instructions |
| `INST_SIMD_LD` | `0x98` | SIMD/FP load instructions |
| `INST_SIMD_ST` | `0x99` | SIMD/FP store instructions |
| `INST_SIMD_ALU` | `0x9a` | SIMD/FP ALU operations |
| `INST_LDST` | `0x9b` | All load/store instructions |
| `INST_BARRIER` | `0x9c` | Data barrier instructions (DSB, DMB, ISB) |

### Branch Prediction

| Event Name | Hex ID | Description |
|---|---|---|
| `BRANCH_MISPRED_NONSPEC` | `0xcb` | All mispredicted branches (non-speculative) |
| `BRANCH_COND_MISPRED_NONSPEC` | `0xc5` | Conditional branch mispredictions |
| `BRANCH_INDIR_MISPRED_NONSPEC` | `0xc6` | Indirect branch mispredictions |
| `BRANCH_RET_INDIR_MISPRED_NONSPEC` | `0xc8` | Return instruction mispredictions |
| `BRANCH_CALL_INDIR_MISPRED_NONSPEC` | `0xca` | Indirect call mispredictions |

### L1 Data Cache & TLB

| Event Name | Hex ID | Description |
|---|---|---|
| `L1D_TLB_ACCESS` | `0xa0` | L1 data TLB accesses |
| `L1D_TLB_MISS` | `0xa1` | L1 data TLB misses |
| `L1D_TLB_MISS_NONSPEC` | `0xc1` | L1 data TLB misses (non-speculative) |
| `L1D_TLB_FILL` | `0x05` | L1 data TLB fills |
| `L1D_CACHE_MISS_LD` | `0xa3` | L1 data cache load misses |
| `L1D_CACHE_MISS_ST` | `0xa2` | L1 data cache store misses |
| `L1D_CACHE_MISS_LD_NONSPEC` | `0xbf` | L1 data cache load misses (non-speculative) |
| `L1D_CACHE_MISS_ST_NONSPEC` | `0xc0` | L1 data cache store misses (non-speculative) |
| `L1D_CACHE_WRITEBACK` | `0xa8` | L1 data cache dirty line writebacks |

### L1 Instruction Cache & TLB

| Event Name | Hex ID | Description |
|---|---|---|
| `L1I_TLB_FILL` | `0x04` | L1 instruction TLB fills |
| `L1I_TLB_MISS_DEMAND` | `0xd4` | L1 instruction TLB misses (demand) |
| `L1I_CACHE_MISS_DEMAND` | `0xdb` | L1 instruction cache misses (demand) |

### L2 TLB

| Event Name | Hex ID | Description |
|---|---|---|
| `L2_TLB_MISS_INSTRUCTION` | `0x0a` | L2 TLB miss for instructions |
| `L2_TLB_MISS_DATA` | `0x0b` | L2 TLB miss for data |

### MMU / Page Table Walk

| Event Name | Hex ID | Description |
|---|---|---|
| `MMU_TABLE_WALK_INSTRUCTION` | `0x07` | Page table walks for instructions |
| `MMU_TABLE_WALK_DATA` | `0x08` | Page table walks for data |
| `MMU_VIRTUAL_MEMORY_FAULT_NONSPEC` | `0x0d` | Virtual memory faults (non-speculative) |

### Load/Store Unit

| Event Name | Hex ID | Description |
|---|---|---|
| `LD_UNIT_UOP` | `0xa6` | Load unit micro-operations |
| `ST_UNIT_UOP` | `0xa7` | Store unit micro-operations |
| `LDST_X64_UOP` | `0xb1` | 64-byte boundary crossing load/stores |
| `LDST_XPG_UOP` | `0xb2` | Page-crossing load/stores |
| `LD_NT_UOP` | `0xe6` | Non-temporal load hint micro-ops |
| `ST_NT_UOP` | `0xe5` | Non-temporal store hint micro-ops |

### Atomics / Exclusives

| Event Name | Hex ID | Description |
|---|---|---|
| `ATOMIC_OR_EXCLUSIVE_SUCC` | `0xb3` | Successful atomic/exclusive operations |
| `ATOMIC_OR_EXCLUSIVE_FAIL` | `0xb4` | Failed atomic/exclusive operations |

### Memory Ordering

| Event Name | Hex ID | Description |
|---|---|---|
| `ST_MEMORY_ORDER_VIOLATION_NONSPEC` | `0xc4` | Store memory ordering violations (non-speculative) |

### Map/Rename Unit

| Event Name | Hex ID | Description |
|---|---|---|
| `MAP_STALL` | `0x76` | Map/rename unit stalls (any reason) |
| `MAP_STALL_DISPATCH` | `0x70` | Map/rename stalls due to dispatch |
| `MAP_REWIND` | `0x75` | Map/rename rewinds |
| `MAP_INT_UOP` | `0x7c` | Integer micro-ops mapped |
| `MAP_LDST_UOP` | `0x7d` | Load/store micro-ops mapped |
| `MAP_SIMD_UOP` | `0x7e` | SIMD/FP micro-ops mapped |
| `MAP_DISPATCH_BUBBLE` | `0xd6` | Dispatch bubbles (unmapped cycles) |

### Frontend / Fetch

| Event Name | Hex ID | Description |
|---|---|---|
| `FETCH_RESTART` | `0xde` | Fetch unit restarts |
| `FLUSH_RESTART_OTHER_NONSPEC` | `0x84` | Pipeline flushes (non-speculative, other causes) |

### Unknown / Undocumented

These events are defined in the kernel driver but have unknown semantics:

| Event Name | Hex ID |
|---|---|
| `UNKNOWN_9f` | `0x9f` |
| `UNKNOWN_f5` | `0xf5` |
| `UNKNOWN_f6` | `0xf6` |
| `UNKNOWN_f7` | `0xf7` |
| `UNKNOWN_f8` | `0xf8` |
| `UNKNOWN_fd` | `0xfd` |

## Named Events in Linux perf

Only **two** events are mapped to friendly names in the kernel driver:

```
apple_firestorm_pmu/cycles/       # PMC0 fixed counter
apple_firestorm_pmu/instructions/ # PMC1 fixed counter
apple_icestorm_pmu/cycles/        # PMC0 fixed counter
apple_icestorm_pmu/instructions/  # PMC1 fixed counter
```

All other events must be accessed via raw hex IDs (e.g., `apple_firestorm_pmu/r8c/` for `INST_ALL`).

## Discovering More Events

Apple's macOS ships with PMU event databases in `/usr/share/kpep/`. The M1 (A14) events
are in `a14.plist`. These contain hundreds of additional events beyond what the Linux kernel
defines. Community tools can convert these to Linux perf format:

- **[jiegec/apple-pmu](https://github.com/jiegec/apple-pmu)** — Dumps kpep definitions to markdown
- **[cyyself/m1-pmu-gen](https://github.com/cyyself/m1-pmu-gen)** — Generates Linux perf event tables from kpep
- **[ibireme's kperf demo](https://gist.github.com/ibireme/173517c208c7dc333ba962c1f0d67d12)** — Reverse-engineered macOS kperf framework

## Limitations

1. **No VM support** — Apple does not virtualize the PMU
2. **No official documentation** — Almost all event semantics are reverse-engineered
3. **Counter affinity** — Not all events work on all configurable counters (PMC2–9)
4. **Big.LITTLE asymmetry** — Firestorm and Icestorm cores may support different event sets
5. **Only 2 friendly names** — The kernel maintainer requires Apple documentation before adding more named events

## References

- [Linux kernel driver source](https://github.com/torvalds/linux/blob/master/drivers/perf/apple_m1_cpu_pmu.c)
- [Asahi Linux Wiki — perf on M1 systems](https://leo3418.github.io/asahi-wiki-build/perf-on-m1-systems/)
- [Dougall Johnson's Firestorm documentation](https://dougallj.github.io/applecpu/firestorm.html)
- [jiegec/apple-pmu — kpep event dump](https://github.com/jiegec/apple-pmu)
- [cyyself/m1-pmu-gen — Linux perf event table generator](https://github.com/cyyself/m1-pmu-gen)
- [ibireme's kperf/kpc demo](https://gist.github.com/ibireme/173517c208c7dc333ba962c1f0d67d12)
- [Asahi Linux Progress Report (Oct-Nov 2021)](https://asahilinux.org/2021/12/progress-report-oct-nov-2021/)
- [LWN — CPU PMU driver for Apple M1](https://lwn.net/Articles/884116/)
