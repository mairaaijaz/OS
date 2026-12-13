#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

// usage: schedtest T prog1[:tickets] [prog2[:tickets] ...]
// Forks one child per prog (setting tickets if :N is given), pauses for T ticks,
// prints one CSV line per child (pid,name,tickets,rticks,nsched),
// then kills and reaps the children.
#define MAXC 16

int
main(int argc, char *argv[])
{
  int pids[MAXC];
  int nc = 0;
  struct pinfo ps[64];

  if (argc < 3) {
    fprintf(2, "usage: schedtest T prog[:tickets]...\n");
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
      char prog[32];
      int tix = 0;
      char *s = argv[i];
      int k = 0;
      while (s[k] && s[k] != ':' && k < 31) {
        prog[k] = s[k];
        k++;
      }
      prog[k] = 0;
      if (s[k] == ':') {
        tix = atoi(&s[k + 1]);
        if (settickets(tix) < 0) {
          fprintf(2, "schedtest: settickets(%d) failed\n", tix);
          exit(1);
        }
      }
      char *args[] = {prog, 0};
      exec(prog, args);
      fprintf(2, "schedtest: exec %s failed\n", prog);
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
          printf("%d,%s,%d,%d,%d\n", ps[i].pid, ps[i].name, ps[i].tickets, ps[i].rticks, ps[i].nsched);
      }
    }
  }

  for (int j = 0; j < nc; j++)
    kill(pids[j]);
  for (int j = 0; j < nc; j++)
    wait(0);
  exit(0);
}
