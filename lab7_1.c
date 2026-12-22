#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

// wait(&status) or wait(NULL)
// wait(child_pid, &status, options) -- wait for a specific child


//  waitpid(pid, &status, 0);
//         if (WIFEXITED(status))
//             printf("Child exited with %d\n", WEXITSTATUS(status));


int main(){
    pid_t pid, mypid, myppid;   
    pid = getpid()

    return 0;
}