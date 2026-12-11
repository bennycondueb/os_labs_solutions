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

int SUCCESS = 1, PROBLEM = -1;

void routine_bcd();
void routine_b();
void routine_c();
void routine_d();

int main(int argc, char *argv[]) {

    printf("Whatever A needs to do\n");
    routine_bcd();

    return 0;
}

void routine_bcd(){
    char buffer;
    char text[] = "BCD";
    int n, index = 0, result;
 
    for (size_t i = 0; i < 3; i++) {
        // pipe initialization
        int parent_child[2]; // parent writes -> child reads
        int child_parent[2]; // child writes -> parent reads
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
                        routine_b();
                    case 'C': 
                        routine_c();
                    case 'D':
                        routine_d();
                    default: 
                        // continue;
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

        exit(SUCCESS);
    }
}

void routine_b(){
    printf("Whatever B needs to do\n");
}

void routine_c(){
    printf("Whatever C needs to do\n");

    int message = 1;
    int buffer, n;

    // pipe initialization
    int parent_child[2]; // parent writes -> child reads
    int child_parent[2]; // child writes -> parent reads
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
}

void routine_d(){
    printf("Whatever D needs to do\n");

    printf("Whatever H needs to do\n");
}