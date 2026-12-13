#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/pinfo.h"
#include "user/user.h"

static char *states[] = {"unused", "used", "sleep", "runble", "run", "zombie"};

int
main(int argc, char *argv[])
{
  struct pinfo ps[64];
  int n = getpinfo(ps, 64);
  if (n < 0) {
    printf("ps: getpinfo failed\n");
    exit(1);
  }
  printf("PID\tSTATE\tNSYSCALL\tTICKETS\tRTICKS\tNSCHED\tNAME\n");
  for (int i = 0; i < n; i++) {
    printf("%d\t%s\t%d\t\t%d\t%d\t%d\t%s\n", ps[i].pid, states[ps[i].state], ps[i].nsyscall,
           ps[i].tickets, ps[i].rticks, ps[i].nsched, ps[i].name);
  }
  exit(0);
}
