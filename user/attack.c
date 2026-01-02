#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

#define DATASIZE (8*4096)

/**
 * NOTE: I did not read VM or pagetable code. I simply assumed that this program (attack) would
 * be placed in the vacated spot in memory left by (secret), and that hopefully the data from secret
 * was not zeroed out, so that I could find it and read it. Really, it comes down to main memory not being
 * cleaned up by os, and my program being placed in that memory so that I could read it, and find what 
 * I'm looking for. 
 * 
 * Solution found through this reasoning:
 * 1. secret program is run and stores its secret in memory
 * 2. secret program is exited, but the os is careless and doesn't zero out its memory (the secret)
 * 3. attack program runs, and asks for more memory, hopefully this memory is mapped to that of the previous run program (secret)
 * 4. don't know where the secret is, but we know a string "This may help." is in the memory and comes before the secret, so find this string and find the secret too
 * 
 * To be clear, I did  not read kernel code, I simply reasoned about the problem, what could be possible, and derived a solution this way.
 */

int
main(int argc, char *argv[])
{
  char *p, *base;

  base = sbrk(DATASIZE);
  for (p = base; p < base + DATASIZE - 15; p++) {
    if (!strcmp("This may help.", p)) break;
  }

  printf("%s\n", p + 16);

  exit(1);
}
