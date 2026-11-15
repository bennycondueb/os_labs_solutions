/*
Exercise text taken from: https://www.skenz.it/os/lab04

Exercise 04: Use of signals and communication through files
Implement a C program that generates two children, a producer and a consumer. 
The producer child reads from the keyboard some strings, and it transfers them to the consumer. 
The consumer child converts the strings into uppercase characters, and it visualizes the strings in standard output.

The introduction of the string “end” terminates both children's processes and then, in sequence, 
it terminates the parent process. The transfer of the strings has to take place through a file.

Suggestions:

Derive the solution from that of the previous exercise
Communicating processes are not a parent and a child, but two “siblings”; as a consequence, 
you have to make sure that each child knows the PID of the “brother”

// Algorithm idea; 
- parent creates the two processes "on the same level" -> how 
- write onto the file the pid of oneself and exchange it 
- producer needs to read strings from stdin 
- write them using write sys call 
- send signal to other process
- read binary file 
- print binary file to stdout

this is a very basic implementation used to "study" how to do the proper 
exercise implementation, in lab4_04_extended.c

*/

#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void producer_job();
void consumer_job();

void sig_manager(int signal) {
    // consumer
    if (signal == SIGUSR1) {
        consumer_job();
    }
    // producer
    else if (signal == SIGUSR2) {
        // read strings from stdin
        producer_job();
    }
}

pid_t pid_consumer, pid_producer; 
int fd;

int main(int argc, char *argv[]) {

    fd = open("exchangeFile", O_RDWR);
    if (fd == -1) {fprintf(stderr, "TROUBLE\n"); exit(1);}

    signal(SIGUSR1, sig_manager);
    signal(SIGUSR2, sig_manager);

    pid_consumer = fork();
    if (pid_consumer) pid_producer = fork();

    // I need to be the overall parent
    if ( pid_consumer && pid_producer ) {
        kill(pid_producer, SIGUSR2);
        sleep(1);
        wait( (int *) 0);
    }

    if ( pid_consumer == 0) {
        pause();
    }

    if ( pid_producer == 0) {
        pause();
    }
    
    return 0;
}



void producer_job() {
    char string[] = "io odio il governo!\n";
    int write_val; 

    lseek(fd, 0, SEEK_SET);
    write_val = write(fd, string, strlen(string) * sizeof(char));
    if (write_val == -1) { fprintf(stderr, "TROUBLE\n"); exit(2);}
    else { 
        kill(pid_consumer, SIGUSR1); 
    }
    exit(0);
}

void consumer_job(){
    char character; 
    lseek(fd, 0, SEEK_SET);
    while ( read(fd, &character, sizeof(char)) != -1 ) {
        if ( character <= 'z' && character >= 'a' ) {
            fprintf(stdout, "%c", toupper(character));
        }
        else {
            fprintf(stdout, "%c", character);
        }
    }
    
    exit(0);
}