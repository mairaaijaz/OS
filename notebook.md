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
