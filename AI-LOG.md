# AI Log

(Entries start with initials: MA)

## 2026-12-06  [MA]  Milestone 1
Tool: Antigravity assistant
Asked: setup help, WSL/QEMU check, usertests baseline, explanations and code cross-check
Verified: baseline usertests -q passed on the untouched tree
Used: code for tasks 1.2-1.4 written by me and cross-checked only

## 2026-12-07  [MA]  Milestone 1 (correction and update)
Tool: Antigravity assistant
Asked: implement tasks 1.2-1.4 (getpinfo, ps, nsyscall) and test them.
Used: the assistant wrote the code for kernel/pinfo.h, getpinfo_proc() in proc.c, sys_getpinfo,
      the syscall wiring, user/ps.c, user/pinfotest.c and the nsyscall counter.
      NOTE: this corrects the 2026-12-06 line above, which said the code was written by me.
Verified: built with make; ran ps and pinfotest in QEMU (bad pointer, max<=0 return -1);
          usertests -q result recorded in notebook.md.
Notebook entry 1 (gdb trace, ecall steps, nsyscall reset) is to be written by me from my own gdb session.

## 2026-12-14  [MA]  Milestone 1 (my own work, added)
Did myself: wrote Notebook Entry 1 (gdb trace for getpinfo and exec, the
            step-by-step ecall-to-sys_getpinfo path, and why nsyscall is reset
            in allocproc()). Reviewed kernel/pinfo.h, kernel/syscall.c,
            kernel/sysproc.c, kernel/proc.c, and user/ps.c, and verified ps,
            bad-pointer cases, and usertests -q.

## 2026-12-14  [MA]  Milestone 2 (my own work, added)
Did myself: wrote Notebook Entry 2 (prediction vs. measurement table for
            T = 200, explanation of why iobound gets 0-1 rticks despite high
            nsched, and why rticks is counted in clockintr()). Checked
            clockintr() in kernel/trap.c for CPUS=1 and CPUS=3 and reviewed
            user/spin.c, user/iobound.c, and user/schedtest.c.

## 2026-12-14  [MA]  Milestone 3 (my own work, added)
Did myself: wrote Notebook Entry 3 (student ID seed 28552 in kernel/rand.c, the
            two-pass locking design in scheduler(), and the Makefile -D
            rebuild bug story and .sched stamp fix). Reviewed kernel/rand.c,
            sys_settickets(), and the 4-way usertests -q stress results.
