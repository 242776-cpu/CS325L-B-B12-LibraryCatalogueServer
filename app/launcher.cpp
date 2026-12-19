// Compatibility launcher for CMake and Qt Creator. Use the same lab as run.sh.
#include <unistd.h>
#include <cstdio>
#ifndef LAB_ROOT
#define LAB_ROOT ".."
#endif
int main(){
    if(chdir(LAB_ROOT)==0)
        execl("/bin/bash","bash","run.sh",(char*)nullptr);
    perror("B12 launch");
    return 1;
}
