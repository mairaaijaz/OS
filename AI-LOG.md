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

## 2026-12-09  [MA]  Milestone 2
Tool: Antigravity assistant
Asked: implement tasks 2.1-2.4 (rticks, nsched, spin, iobound, schedtest, baseline measurements).
Used: the assistant wrote the code for rticks in clockintr(), nsched in scheduler(), user/spin.c,
      user/iobound.c, user/schedtest.c, and ran the baseline scripts to produce data/baseline.csv.
Verified: usertests -q passed on CPUS=1; baseline 3-spin 1-CPU split was 67/67/67;
          I reviewed the code and wrote Notebook Entry 2.

## 2026-12-13  [MA]  Milestone 3
Tool: Antigravity assistant
Asked: implement tasks 3.1-3.4 (tickets, settickets, kernel/rand.c, lottery scheduler, stress tests).
Used: the assistant wrote the code for tickets/settickets, kernel/rand.c (seeded with 28552U),
      and the SCHED=LOTTERY / SCHED=RR scheduler in kernel/proc.c and Makefile.
Verified: schedtest 500 spin:10 spin:30 on CPUS=1 gave 142 vs 369 ticks (~27.8% / 72.2%);
          all 4 usertests -q runs (LOTTERY/RR x CPUS=1/3) passed; I wrote Notebook Entry 3.

## 2026-12-14  [MA]  Milestone 4
Tool: Antigravity assistant
Asked: run Task 4.1 trials (K=52), generate plots, verify Task 4.3 claims, and build report.pdf and LMS zip.
Used: the assistant added the .sched stamp in Makefile, ran the 9 single-boot QEMU trials for
      data/m4_ratio.csv, generated data/m4_plots.png, and formatted report.pdf and CSE331-GP-28552.zip.
Verified: checked SCHED=RR <-> SCHED=LOTTERY auto-rebuild, checked Task 4.3 claims against kernel/proc.c,
          and reviewed report.pdf.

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

## 2026-12-14  [MA]  Milestone 4 (my own work, added)
Did myself: reviewed the single-boot Task 4.1 data (K = 52, tickets 10/10/50
            at T = 50, 200, 1000) and plots, verified Task 4.3 claims against
            kernel/proc.c line numbers, and reviewed report.pdf.
