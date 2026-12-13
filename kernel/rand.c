#include "types.h"
#include "param.h"
#include "riscv.h"
#include "spinlock.h"
#include "defs.h"

// Xorshift32 PRNG protected by a spinlock for multi-CPU safety.
// Seeded with the student ID digits (28552).
static struct spinlock randlock;
static uint32 rand_state = 28552U;

void
randinit(void)
{
  initlock(&randlock, "rand");
}

uint32
rand(void)
{
  uint32 x;
  acquire(&randlock);
  x = rand_state;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  if (x == 0)
    x = 28552U;
  rand_state = x;
  release(&randlock);
  return x;
}
