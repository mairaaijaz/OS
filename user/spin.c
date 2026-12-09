#include "kernel/types.h"
#include "user/user.h"

// Pure CPU loop: never sleeps, never exits.
int
main(void)
{
  volatile unsigned long x = 0;
  for (;;)
    x++;
  exit(0);
}
