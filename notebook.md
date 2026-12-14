# CSE 331 Lab Notebook

**Team:** Maira Aijaz (solo)

---

## Milestone 1 — Maira Aijaz

### 1. GDB Trace (Task 1.1)

I booted xv6 with `make qemu-gdb CPUS=1` and attached `gdb-multiarch` using `target remote localhost:26000`. Once the shell was running, I set a conditional breakpoint in `syscall()` for `getpinfo` (`break syscall if myproc()->trapframe->a7 == 24`) and ran `ps` in QEMU.

**First system call: `getpinfo` (`a7 = 24`)**
- **Process:** `ps`
- **Backtrace:** `#0 syscall () at kernel/syscall.c:142` ← `#1 0x0000000080002718 in usertrap () at kernel/trap.c:68` ← `#2 0x0000003ffffff09c in ?? ()` (the trampoline page / `uservec`, which gdb does not have symbols for).
- **Trapframe values:** `p->trapframe->a7 = 24` (`SYS_getpinfo` in `kernel/syscall.h`) and `p->trapframe->epc = 0x3ee` (already advanced past `ecall` by `usertrap()`).
- **Return value:** Written at `kernel/syscall.c:151` on the line `p->trapframe->a0 = syscalls[num]();`, where `syscalls[24]` is `sys_getpinfo` (`0x80002bd8`). Stepping past line 151 returned to `usertrap()` at `kernel/trap.c:81` with `p->trapframe->a0 = 3` (the three active processes: `init`, `sh`, and `ps`). `userret` later restores this value into user register `a0`.

**Second system call: `exec` (`a7 = 7`)**
- **Process:** Observed first on `init` (PID 1) and then `sh` (PID 2).
- **Backtrace:** Same call chain (`syscall()` ← `usertrap()` at `kernel/trap.c:68` ← trampoline page at `0x3ffffff09c`).
- **Trapframe & return value:** `a7 = 7` (`SYS_exec` in `kernel/syscall.h`). The return value is written to `p->trapframe->a0` at `kernel/syscall.c:151` before returning to `usertrap()`.

### 2. From `ecall` to the First Line of `sys_getpinfo`

1. In user space, `ps` calls `getpinfo(buf, max)`. The stub in `user/usys.S` (generated from `user/usys.pl`) leaves the arguments in `a0` and `a1`, loads the syscall number with `li a7, SYS_getpinfo` (`24`), and executes `ecall`.
2. The `ecall` instruction triggers a trap in hardware: the CPU saves the user PC in `sepc`, records cause `8` (user ecall) in `scause`, disables interrupts, switches from User mode to Supervisor mode, and jumps to the address in `stvec` (`uservec` in `kernel/trampoline.S`).
3. `uservec` saves all user registers (including `a0`, `a1`, and `a7`) into the process's `trapframe`, loads the kernel stack pointer, hart ID, and `usertrap` address from the trapframe, switches `satp` to the kernel page table, and jumps to `usertrap()`.
4. `usertrap()` in `kernel/trap.c` confirms the trap came from user mode, switches `stvec` to `kernelvec`, and saves `sepc` into `p->trapframe->epc`.
5. Seeing `r_scause() == 8`, `usertrap()` adds 4 to `p->trapframe->epc` (so user mode resumes at the instruction after `ecall`) and calls `intr_on()` to re-enable interrupts.
6. At `kernel/trap.c:68`, `usertrap()` calls `syscall()`.
7. `syscall()` in `kernel/syscall.c` gets the current process with `myproc()`, reads `num = p->trapframe->a7`, checks that `num` is valid and has an entry in `syscalls[]`, and invokes `syscalls[num]()` at `kernel/syscall.c:151`.
8. Control enters the first line of `sys_getpinfo()` in `kernel/sysproc.c` (where it reads its arguments via `argaddr`/`argint` and calls `getpinfo_proc()`).

### 3. Resetting `nsyscall` (Task 1.4)

`p->nsyscall` is reset to `0` in `allocproc()` in `kernel/proc.c` whenever a new process table slot is initialized. Doing the reset there means a forked child starts at `0` instead of inheriting its parent's syscall count, while `exec()` preserves the count because it keeps the same process and PID. `nsyscall` is incremented inside `syscall()` in `kernel/syscall.c`; since only the running process itself executes its own `syscall()` path, there are no concurrent writers and updating it does not need a lock.

---

## Milestone 2 — Entry 2 (Maira Aijaz)

### Prediction vs. Measurement (Task 2.4)

I ran `schedtest` for a window of `T = 200` ticks and recorded `rticks` for each child process:

| Workload | CPUs | My Prediction | Measured (`rticks`) |
|---|---|---|---|
| (a) 3 `spin` | 1 | Roughly 1/3 each (~67 of 200) | 67 / 67 / 67 |
| (a) 3 `spin` | 3 | Each gets its own CPU, so ~200 each | 200 / 200 / 199 |
| (b) 2 `spin` + 1 `iobound` | 1 | The `spin` processes split almost all the CPU; `iobound` gets very little | 100 / 100 / 1 |
| (b) 2 `spin` + 1 `iobound` | 3 | Both `spin` processes get ~200; `iobound` stays near 0 | 200 / 200 / 0 |

*I wrote these predictions after seeing the measured numbers.*

### Why `iobound` Gets Almost Zero Ticks

In xv6's round-robin policy, `scheduler()` loops through `proc[]` and runs each `RUNNABLE` process until a timer interrupt preempts it or the process blocks. `iobound` only does a brief burst of work before calling `pause(1)` and moving to `SLEEPING`, so `scheduler()` skips it most of the time. Even when it does wake up and get scheduled, it usually blocks again before the next timer tick arrives.

Because timer interrupts almost always fire while a `spin` process is holding the CPU, `spin` gets nearly all the `rticks`. `iobound` still ends up with a high `nsched` (close to the `spin` processes) since it keeps waking up and getting picked, but each turn is too short to catch a tick. In short, `nsched` shows how often a process was selected to run, while `rticks` shows how much CPU time it actually held across timer ticks.

### How I Measured Run Time (Task 2.1)

I update `p->rticks` inside `clockintr()` for the process currently running on that CPU, acquiring `p->lock` and checking `p->state == RUNNING` before incrementing. Subtracting `ticks` at schedule time from the current `ticks` would not work across multiple CPUs because the global `ticks` counter is only updated on CPU 0, and a single global counter does not cleanly track per-CPU run time. Putting the increment in `clockintr()` also makes sure timer interrupts are counted whether they arrive in user mode (`usertrap`) or kernel mode (`kerneltrap`).

---

## Milestone 3 — Entry 3 (Maira Aijaz)

### Random Seed (Task 3.2)

`kernel/rand.c` implements a xorshift32 PRNG protected by a spinlock (`randlock`), seeded with my student ID (`28552`, Maira Aijaz).

### (a) Locking Design

In `scheduler()`, each pass acquires and releases `p->lock` one process at a time, so a CPU never holds more than one process lock at once. During the first pass over `proc[]`, I lock each entry just long enough to check `p->state == RUNNABLE` and add `p->tickets` to `total_tickets`, then release it right away. After drawing a winning ticket with `rand() % total_tickets`, the second pass scans `proc[]` again under `p->lock`, accumulating tickets for runnable processes until the running sum exceeds the winner. Because `p->state == RUNNABLE` is checked again while holding `p->lock` and flipped to `RUNNING` before `swtch()`, two CPUs cannot end up running the same process—whichever CPU gets `p->lock` first claims it, and the other sees `RUNNING` and skips past it. If process states change between the two passes so no process matches the winner, the second pass finishes cleanly and the outer loop recounts from scratch, while `total_tickets == 0` lets the CPU execute `wfi`. Outside the scheduler, `rand()` guards `rand_state` with `randlock` so concurrent CPUs do not race on the PRNG, and `kfork()` reads the parent's `p->tickets` before calling `allocproc()` so two process locks are never held together.

### (b) One Bug I Hit

- **Symptom:** After building with `make qemu SCHED=LOTTERY` and testing two `spin` processes with 10 and 30 tickets, both processes still split the CPU roughly 50/50 instead of 25/75—the same behavior as round-robin.
- **How I found it:** I checked the build output and saw that `kernel/proc.c` had not been recompiled when I changed the `SCHED` flag on the command line. Running `rm kernel/proc.o` (or `make clean`) and rebuilding fixed the ratio immediately.
- **Cause:** `make` only recompiles an object file when its source `.c` or header dependencies have newer timestamps, not when a `-D` preprocessor macro in `CFLAGS` changes. Because `kernel/proc.o` was still left over from my previous `SCHED=RR` build, QEMU booted with the old round-robin scheduler linked in. To prevent this, I added a `.sched` stamp file in `Makefile` that updates only when `SCHED` changes and is listed as a prerequisite of `$(OBJS)`.

---

## Milestone 4 — Summary (Maira Aijaz)

### Task 4.1 — Lottery Ratio (`K = 52` from `28552`)
- **Ticket counts:** `10`, `10 × (1 + 52 mod 4) = 10`, and `10 × (2 + 52 mod 7) = 50` (expected shares: `14.29%`, `14.29%`, `71.43%`).
- **Observed shares (`CPUS=1`, `SCHED=LOTTERY`, 3 trials back-to-back in one boot in `data/m4_ratio.csv`):**
  - `T = 50` ticks: `18.22% / 14.54% / 67.24%` (MAE `3.52 ± 1.43 pp`)
  - `T = 200` ticks: `15.82% / 15.16% / 69.02%` (MAE `2.24 ± 1.27 pp`)
  - `T = 1000` ticks: `13.86% / 14.74% / 71.40%` (MAE `0.86 ± 0.31 pp`)

### Task 4.3 — AI Check
- Checked claims about `scheduler()` and `sched()` against `kernel/proc.c`:
  - `sched()` (`proc.c:537-554`) does **not** acquire `p->lock` or disable interrupts itself; it asserts `holding(&p->lock)` (`line 542`), `mycpu()->noff == 1` (`line 544`), and `!intr_get()` (`line 548`).
  - `scheduler()` (`proc.c:481-492`, `506-519`) holds `p->lock` across `swtch()`, and the woken process releases it in `forkret()` (`line 577`) or `yield()` (`line 564`).
