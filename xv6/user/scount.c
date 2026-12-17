#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int first;
  int second;
  int pid;
  int status = -1;

  first = getsyscallcount();
  second = getsyscallcount();

  if (second != first + 1) {
    printf("FAIL: counter did not increase by one (first=%d second=%d)\n",
           first, second);
    exit(1);
  }

  pid = fork();
  if (pid < 0) {
    printf("FAIL: fork failed\n");
    exit(1);
  }

  if (pid == 0) {
    int child_count = getsyscallcount();
    if (child_count != 1) {
      printf("FAIL: child counter should start independently (got %d)\n",
             child_count);
      exit(1);
    }
    printf("Child counter starts independently: PASS\n");
    exit(0);
  }

  if (wait(&status) != pid || status != 0) {
    printf("FAIL: child test failed or was not reaped\n");
    exit(1);
  }

  printf("Counter increments correctly: PASS\n");
  printf("Per-process syscall counting: PASS\n");
  exit(0);
}
