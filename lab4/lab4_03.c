/*
Exercise text taken from: https://www.skenz.it/os/lab04

Write a program that, using signals, synchronize two processes (a parent and it child) in a way that they print alternatively a specific message.

The following is an example of output:

Child Woke-up
Father Woke-up
Child Woke-up
Father Woke-up
Child Woke-up
Father Woke-up
Child Woke-up
Father Woke-up
...
Insert appropriate sleep to avoid race conditions.

*/


#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

void signal_manager(int signal) {
    if (signal == SIGUSR1) {
        fprintf(stdout, "Hi I'm process %d with parent %d !! \n", getpid(), getppid());
    }
    else if (signal == SIGUSR2) {
        fprintf(stdout, "Hi I'm process %d !! I'm the BOSS !! \n", getpid());
    }
}

int main(int argc, char *argv[]) {

    pid_t pid; 


    for (size_t i = 0; i < 10; i++) {
        pid = fork(); 

        signal(SIGUSR1, signal_manager);
        signal(SIGUSR2, signal_manager);

        // child
        if ( ! pid) {
            sleep(1);
            raise(SIGUSR1);
            kill(getppid(), SIGUSR2);
            exit(0);
        }
        // parent
        else {
            sleep(1);
            wait (( int *) 0); 
        }
    }
    

    return 0;
}