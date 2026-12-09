#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

// usage: schedtest T prog1 [prog2 ...]
// Forks one child per prog (exec'd with no arguments), pauses for T ticks,
// prints one CSV line per child (pid,name,tickets,rticks,nsched),
// then kills and reaps the children.
// tickets is 0 until the lottery scheduler (milestone 3) exists.
#define MAXC 16

int
main(int argc, char *argv[])
{
  int pids[MAXC];
  int nc = 0;
  struct pinfo ps[64];

  if (argc < 3) {
    fprintf(2, "usage: schedtest T prog...\n");
    exit(1);
  }
  int T = atoi(argv[1]);
  for (int i = 2; i < argc && nc < MAXC; i++) {
    int pid = fork();
    if (pid < 0) {
      fprintf(2, "schedtest: fork failed\n");
      exit(1);
    }
    if (pid == 0) {
      char *args[] = {argv[i], 0};
      exec(argv[i], args);
      fprintf(2, "schedtest: exec %s failed\n", argv[i]);
      exit(1);
    }
    pids[nc++] = pid;
  }

  pause(T);

  int n = getpinfo(ps, 64);
  if (n < 0) {
    fprintf(2, "schedtest: getpinfo failed\n");
  } else {
    printf("pid,name,tickets,rticks,nsched\n");
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < nc; j++) {
        if (ps[i].pid == pids[j])
          printf("%d,%s,%d,%d,%d\n", ps[i].pid, ps[i].name, 0, ps[i].rticks, ps[i].nsched);
      }
    }
  }

  for (int j = 0; j < nc; j++)
    kill(pids[j]);
  for (int j = 0; j < nc; j++)
    wait(0);
  exit(0);
}
