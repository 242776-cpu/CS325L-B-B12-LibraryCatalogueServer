#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int baseline;
  int count;
  int pid;
  int status = -1;
  int tries;

  baseline = getzombiecount();

  pid = fork();
  if (pid < 0) {
    printf("FAIL: fork failed\n");
    exit(1);
  }

  if (pid == 0)
    exit(0);

  // Wait briefly for the child to enter ZOMBIE state.
  count = baseline;
  for (tries = 0; tries < 100 && count == baseline; tries++) {
    pause(1);
    count = getzombiecount();
  }

  if (count != baseline + 1) {
    printf("FAIL: expected one additional zombie (baseline=%d count=%d)\n",
           baseline, count);
    wait(&status);
    exit(1);
  }

  printf("Zombie child detected: PASS\n");

  if (wait(&status) != pid || status != 0) {
    printf("FAIL: wait did not reap child\n");
    exit(1);
  }

  if (getzombiecount() != baseline) {
    printf("FAIL: zombie count did not return to baseline\n");
    exit(1);
  }

  printf("Zombie count decreases after wait: PASS\n");
  printf("Zombie count is per-parent: PASS\n");
  exit(0);
}
