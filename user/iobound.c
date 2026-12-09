#include "kernel/types.h"
#include "user/user.h"

// A short burst of computation, then pause(1), repeated forever.
int
main(void)
{
  volatile unsigned long x = 0;
  for (;;) {
    for (int i = 0; i < 200000; i++)
      x++;
    pause(1);
  }
  exit(0);
}
