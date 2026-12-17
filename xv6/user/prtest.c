#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int pid;

  printf("Testing setpriority syscall...\\n");

  if (setpriority(8) != 0) {
    printf("Setting valid priority: FAIL\n");
    exit(1);
  }
  printf("Setting valid priority: PASS\n");

  pid = fork();
  if (pid < 0) {
    printf("Fork: FAIL\n");
    exit(1);
  }

  if (pid == 0) {
    if (setpriority(10) != 0) {
      printf("Child priority update: FAIL\n");
      exit(1);
    }
    printf("Child priority update: PASS\n");
    exit(0);
  }

  wait(0);

  if (setpriority(11) != -1 || setpriority(-1) != -1) {
    printf("Rejecting invalid priorities: FAIL\n");
    exit(1);
  }
  printf("Rejecting invalid priorities: PASS\n");

  if (setpriority(5) != 0) {
    printf("Restoring default priority: FAIL\n");
    exit(1);
  }
  printf("Restoring default priority: PASS\n");

  exit(0);
}
