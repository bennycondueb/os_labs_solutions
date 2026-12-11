/*
Exercise text taken from: https://www.skenz.it/os/lab08

Given the following precedence graph:

       A  <--------
    /  |  \       ^
   /   |   \      |
  B    C    D     |
  |   / \   |     |
  |  /   \  |     |
  | E    F  |     |
  |  \   /  |     |
  |   \ /   |     |
  |    G    H     |
   \   |   /      |
    \  |  /       |
       I  ---------
in which each vertex corresponds to an independent task (a process or a thread).
Implement it with the following ways, and using the minimum number of semaphores.
Each task corresponds to a process.
Each process is (re-)created and destroyed at each iteration of the principal cycle.
Semaphores are implemented by means of pipes.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define STANDARD_PROCESSES 3
#define PIPE_DIMENSION 2

int SUCCESS = 1, PROBLEM = -1;

void routine_bcd(int[], int[], int[]);
void routine_b(int[]);
void routine_c(int[]);
void routine_d(int[]);
void loop();

int main(int argc, char *argv[]) {

    while(true) {
        loop();
    }

    return 0;
}

void routine_bcd(int pipe_b[], int pipe_c[], int pipe_d[]){
    char buffer;
    char text[] = "BCD";
    int n, index = 0, result;
 
    for (size_t i = 0; i < STANDARD_PROCESSES; i++) {
        // pipe initialization
        int parent_child[PIPE_DIMENSION]; // parent writes -> child reads
        int child_parent[PIPE_DIMENSION]; // child writes -> parent reads
        pipe(parent_child);
        pipe(child_parent);

        pid_t child = fork();

        if (! child) {
            close(parent_child[1]); // good practice
            close(child_parent[0]);
            
            // lock
            n = read(parent_child[0], &buffer, sizeof(char));

            // critical section
            if (n != -1) {
                switch(buffer) {
                    case 'B': 
                        routine_b(pipe_b);
                    case 'C': 
                        routine_c(pipe_c);
                    case 'D':
                        routine_d(pipe_d);
                    default:
                }
            }
            else {
                exit(PROBLEM);
            }

            // unlock
            write(child_parent[1], &SUCCESS, sizeof(int));

            close(parent_child[0]);
            close(child_parent[1]);
            exit(SUCCESS);
        }
        else{
            close(parent_child[0]);
            close(child_parent[1]);
            
            // initialize
            write(parent_child[1], &text[index], sizeof(char));
            
            // wait for child
            n = read(child_parent[0], &result, sizeof(int));

            // critical section
            if (n != -1) {
                index++;
            }
            else {
                exit(PROBLEM);
            }
            close(parent_child[1]);
            close(child_parent[0]);
        }
    }
}

void routine_b(int pipe_b[]){
    printf("Whatever B needs to do\n");

    close(pipe_b[0]);
    write(pipe_b[1], &SUCCESS, sizeof(int));
    close(pipe_b[1]);

    exit(SUCCESS);
}

void routine_c(int pipe_c[]){
    printf("Whatever C needs to do\n");

    int message = 1;
    int buffer, n;

    // pipe initialization
    int parent_child[PIPE_DIMENSION]; // parent writes -> child reads
    int child_parent[PIPE_DIMENSION]; // child writes -> parent reads
    pipe(parent_child);
    pipe(child_parent);

    pid_t child = fork();

    if ( ! child ) {
        close(parent_child[1]); // good practice
        close(child_parent[0]);
        
        // lock
        n = read(parent_child[0], &buffer, sizeof(int));
        // critical section
        if (n != -1) {
            printf("Whatever E needs to do\n");
        }
        else {
            exit(PROBLEM);
        }
        // unlock
        write(child_parent[1], &SUCCESS, sizeof(int));
        close(parent_child[0]);
        close(child_parent[1]);
        exit(SUCCESS);
    }
    else {
        close(parent_child[0]);
        close(child_parent[1]);
        
        // initialize
        write(parent_child[1], &message, sizeof(int));
        
        // wait for child
        n = read(child_parent[0], &message, sizeof(int));

        // critical section
        if (n != -1) {
            printf("Whatever F needs to do\n");
        }
        else {
            exit(PROBLEM);
        }
        close(parent_child[1]);
        close(child_parent[0]);
    }

    printf("Whatever G needs to do\n");

    close(pipe_c[0]);
    write(pipe_c[1], &SUCCESS, sizeof(int));
    close(pipe_c[1]);

    exit(SUCCESS);
}

void routine_d(int pipe_d[]){
    printf("Whatever D needs to do\n");

    // no need for pipes, we can be sequential with the functions

    printf("Whatever H needs to do\n");

    close(pipe_d[0]);
    write(pipe_d[1], &SUCCESS, sizeof(int));
    close(pipe_d[1]);

    exit(SUCCESS);
}

void loop(){
    int buffer[STANDARD_PROCESSES];

    // final pipe initialization
    int final_pipe_b[PIPE_DIMENSION];
    int final_pipe_c[PIPE_DIMENSION];
    int final_pipe_d[PIPE_DIMENSION];
    pipe(final_pipe_b);
    pipe(final_pipe_c);
    pipe(final_pipe_d);
    close(final_pipe_b[1]);
    close(final_pipe_c[1]);
    close(final_pipe_d[1]);

    printf("Whatever A needs to do\n");
    routine_bcd(final_pipe_b, final_pipe_c, final_pipe_d);

    read(final_pipe_b[0], &buffer[0], sizeof(int));
    read(final_pipe_c[0], &buffer[1], sizeof(int));
    read(final_pipe_d[0], &buffer[2], sizeof(int));

    printf("Whatever I needs to do\n");
}