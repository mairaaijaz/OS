#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

int
main(void)
{
  struct pinfo ps[64];
  printf("bad pointer: %d\n", getpinfo((struct pinfo *)0xffffffff00, 4));
  printf("unmapped:    %d\n", getpinfo((struct pinfo *)0x80000000, 4));
  printf("max=0:       %d\n", getpinfo(ps, 0));
  printf("max=-1:      %d\n", getpinfo(ps, -1));
  printf("max=1:       %d\n", getpinfo(ps, 1));
  printf("max=64:      %d\n", getpinfo(ps, 64));
  exit(0);
}
