#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// Single CPU. Children announce their priority, then wait on a shared gate.
// One two-byte write makes both runnable before the parent blocks.
static int
dispatch_order(void)
{
  int gate[2], out[2];
  char ch;
  if(pipe(gate) < 0 || pipe(out) < 0)
    return -1;
  for(int i=0; i<2; i++){
    int pid=fork();
    if(pid<0) return -1;
    if(pid==0){
      close(gate[1]);
      close(out[0]);
      if(setpriority(i ? 9 : 1)<0) exit(1);
      write(out[1], "R", 1);
      if(read(gate[0], &ch, 1)!=1) exit(1);
      write(out[1], i ? "H" : "L", 1);
      exit(0);
    }
  }
  close(gate[0]);
  close(out[1]);
  for(int i=0;i<2;i++)
    if(read(out[0], &ch, 1)!=1 || ch!='R') return -1;
  if(write(gate[1], "go", 2)!=2) return -1;
  char first, second;
  if(read(out[0], &first, 1)!=1 || read(out[0], &second, 1)!=1) return -1;
  wait(0);
  wait(0);
  close(gate[1]);
  close(out[0]);
  return first=='H' && second=='L' ? 0 : -1;
}

int
main(void)
{
  int pid;

  printf("Testing setpriority syscall...\n");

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

  int status;
  if(wait(&status)!=pid || status!=0 || dispatch_order()!=0){
    printf("Priority dispatch: FAIL (run with CPUS=1)\n");
    exit(1);
  }
  printf("Priority 9 before priority 1: PASS\n");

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
