/* 

Exercise Text taken from: https://www.skenz.it/os/lab05

Implement the solution of exercise 04 of laboratory 04 (Lab04) 
using pipe for the communication between the two processes.

That is, implement a C program that generates two children, a producer and a consumer. 
The producer child reads from the keyboard some strings, and it transfers them to the consumer. 
The consumer child converts the strings into uppercase characters,
and it visualizes the strings in standard output. 
The transfer of the strings (and synchronization) has to take place through pipes.

Observation: The length of the strings transferred through the pipe is variable
and not known a priori.
It is therefore appropriate to use some communication mechanism/protocol.
For instance, it is possible to transfer in the pipe the dimension of the string
before the string itself, by using a constant number of characters to code this dimension.

Notes: producer writes 1 string into stdin, consumer reads it and outputs it. 
this iterates up until the string "end"
*/

#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define PIPE_DIMENSION 2
#define BUFFER_SIZE 1024

void signal_manager(int);
void producer_routine(int, pid_t);
void consumer_routine(int, pid_t);

int main(int argc, char *argv[]) {

    int fd[PIPE_DIMENSION];
    pid_t producer, consumer;

    signal(SIGUSR1, signal_manager);
    signal(SIGUSR2, signal_manager);

    pipe(fd);
    fprintf(stdout, "Reading From: %d\n", fd[0]);
    fprintf(stdout, "Writing To: %d\n", fd[1]);

    producer = fork();

    // still the parent
    if (producer) {
        consumer = fork();        
    }

    if ( (! producer) ) {
        // we close the reading, as we only want to write
        close(fd[0]);
        producer_routine(fd[1], consumer);
    }
    // if I'm the producer
    else  if ( (! consumer ) && producer ) {
        // we close the writing as we are the consumer
        close(fd[1]);
        consumer_routine(fd[0], producer);
    }
    
    // I'm still the parent
    else {
        wait( (int *) 0);
    }

    return 0;
}

void producer_routine(int fd_write, pid_t consumer_pid){
    char buffer[BUFFER_SIZE];
    size_t buffer_len; 
    fprintf(stdout, "Insert a string: \n");
    while ( fgets(buffer, BUFFER_SIZE, stdin) != NULL) {

        if ( ! strncmp(buffer, "end", strlen("end")) ) {
            break;
        }

        buffer_len = strlen(buffer);

        // first send the size
        write(fd_write, &buffer_len, sizeof(size_t));

        // then send the string
        write(fd_write, buffer, strlen(buffer));

        // we notify and pause
        kill(consumer_pid, SIGUSR1);
        pause();
        fprintf(stdout, "Insert a string: \n");
    }

    // if we want to exit, we ask the consumer to die
    kill(SIGINT, consumer_pid);

    // we wait for the consumer so no zombies
    waitpid(consumer_pid, (int *) 0, WUNTRACED);

    // close the communication
    close(fd_write); 
    exit(0);
}

void consumer_routine(int fd_read, pid_t producer_pid) {
    int n;
    size_t buffer_len;
    while ( true ) {

        // read the buffer length
        n = read(fd_read, &buffer_len, sizeof(size_t));
        if (n == -1) {
            fprintf(stderr, "Troubles Reading! \n");
            exit(69);
        }
        char *buffer = (char *) malloc(sizeof(char) * buffer_len);

        // read the buffer
        n = read(fd_read, buffer, sizeof(char) * buffer_len);
        if (n == -1) {
            fprintf(stderr, "Troubles Reading! \n");
            exit(69);
        }

        // exercise request
        for (size_t i = 0; i < buffer_len; i++) {
            if ( isalpha(buffer[i]) )
                fprintf(stdout, "%c", toupper(buffer[i]));
            else 
                fprintf(stdout, "%c", buffer[i]);
        }

        // tell the producer we are finished
        kill(producer_pid, SIGUSR2);

        // we wait to start again! 
        pause();
    }
    
    // close the communication
    close(fd_read);
    exit(0);    
}

void signal_manager( int signal ) {
    // we don't need to define something :D 
}
