/* 

Exercise taken from: https://www.skenz.it/os/lab05

Since the read operation in a pipe is a “blocking” operation, 
pipes can be used to guarantee a “rigorous” synchronization between processes.

More in detail, using two pipes between two processes, 
the first process can wait for the second process by reading from the first pipe, 
and the second process can wait for the first process by reading from the second pipe.

By using this mechanism, implement the following procedure. 
The parent process generates a child process.

After the creation, both processes want to send messages on standard output (or on a file)
synchronizing so that the messages are (strictly) alternated, for example:

I'm the father (PID=...)
I'm the child  (PID=...)
I'm the father (PID=...)
I'm the child  (PID=...)
I'm the father (PID=...)
I'm the child  (PID=...)
...
Note that you have not to use sleep or pause to synchronize processes, 
and that the derived code has not race conditions. 
The parent sends to the child a specific synchronization message to indicate 
that the execution needs to be terminated.
*/



#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#define PIPE_DIMENSION 2

void parent_routine(int, int);
void child_routine(int, int);

int main(int argc, char *argv[]) {

    // father writes -> child reads
    int fd_father_child[PIPE_DIMENSION];
    // child writes -> father reads
    int fd_child_father[PIPE_DIMENSION];
    pid_t pid; 

    pipe(fd_father_child);
    pipe(fd_child_father);

    pid = fork();

    // parent
    if (pid) {
        close(fd_father_child[1]);
        close(fd_child_father[0]);
        
        parent_routine(fd_father_child[0], fd_child_father[1]);

        // no zombies
        wait( (int *) 0);
        close(fd_father_child[0]);
        close(fd_child_father[1]);
    }
    // child
    else {
        close(fd_father_child[0]);
        close(fd_child_father[1]);
        
        child_routine(fd_child_father[0], fd_father_child[1]);

        close(fd_father_child[1]);
        close(fd_child_father[0]);
    }

    return 0;
}

void parent_routine(int fd_write, int fd_read) {
    int ok_write = 1;
    int ok_read;

    while (true) {
        fprintf(stdout, "I'm the parent\n");
        write(fd_write, &ok_write, sizeof(int));

        read(fd_read, &ok_read, sizeof(int));
    }
}

void child_routine(int fd_write, int fd_read) {
    int ok_write = 1;
    int ok_read;

    while (true) {
        read(fd_read, &ok_read, sizeof(int));
        fprintf(stdout, "I'm the child\n");
        write(fd_write, &ok_write, sizeof(int));
    }

    exit(0);
}