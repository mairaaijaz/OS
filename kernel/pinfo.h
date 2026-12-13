#ifndef PINFO_H
#define PINFO_H

// One record per in-use process, filled in by getpinfo().
// Shared by kernel and user code.
struct pinfo {
  int pid;
  int state;       // enum procstate value (see kernel/proc.h)
  char name[16];
  int nsyscall;    // system calls made by this process
  int rticks;      // timer ticks that arrived while this process was running
  int nsched;      // times the scheduler chose this process
  int tickets;     // lottery tickets held by this process
};

#endif
