/*
Extended solution with respect to 
lab4_04_basic.c

First assumption: max 100 chars per string
*/

#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define BUFFER_SIZE 100

void producer_job();
void consumer_job();


pid_t pid_consumer, pid_producer; 
int fd_consumer, fd_producer;
off_t offset = 0;

void sig_manager(int sig) {
    // consumer
    if (sig == SIGUSR1) {
        signal(SIGUSR1, sig_manager);
        consumer_job();
    }
    // producer
    else if (sig == SIGUSR2) {
        producer_job();
    }
}

int main(int argc, char *argv[]) {

    int status = 0;

    // if the file doesn't exist it gets created
    // if it exists gets truncated
    // if empty is ok
    int fd_init = open("exchangeFile", O_CREAT | O_TRUNC | O_WRONLY, 0666);
    if (fd_init == -1) { fprintf(stderr, "TROUBLE\n"); exit(1); }
    close(fd_init);
   
    signal(SIGUSR1, sig_manager);
    signal(SIGUSR2, sig_manager);

    // only the parent creates the children!
    pid_consumer = fork();
    if (pid_consumer) pid_producer = fork();

    if ( ! pid_consumer ) {
        fd_consumer = open("exchangeFile", O_RDONLY);
        if (fd_consumer == -1) {fprintf(stderr, "TROUBLE\n"); exit(1);}
        while (1) pause();
    } 
    else if ( ! pid_producer ) {
        fd_producer = open("exchangeFile", O_WRONLY );
        if (fd_producer == -1) {fprintf(stderr, "TROUBLE\n"); exit(1);}

        // start the behaviour with the producer
        producer_job();
    } 
    // I need to be the overall parent
    else if ( pid_consumer && pid_producer ) {
        waitpid(pid_producer, &status, 0);
    }
    

    
    return 0;
}


void producer_job() {
    char buffer[BUFFER_SIZE];
    int write_val; 
    lseek(fd_producer, 0, SEEK_SET);

    fprintf(stdout, "Insert some strings!\n");
    fscanf(stdin, "%s", buffer);
    while (strcmp(buffer, "end") != 0) {
        write_val = write(fd_producer, buffer, strlen(buffer) * sizeof(char));
        if (write_val == -1) { fprintf(stderr, "TROUBLE\n"); exit(2);}

        write_val = write(fd_producer, " ", sizeof(char));
        if (write_val == -1) { fprintf(stderr, "TROUBLE\n"); exit(2);}

        usleep(50000);
        kill(pid_consumer, SIGUSR1);
        fscanf(stdin, "%s", buffer);
    }

    kill(pid_consumer, SIGINT);
    exit(0);
}

void consumer_job(){
    char character; 

    lseek(fd_consumer, offset, SEEK_SET);
    while ( read(fd_consumer, &character, sizeof(char)) > 0 ) {
        if ( character <= 'z' && character >= 'a' ) {
            fprintf(stdout, "%c", toupper(character));
        }
        else {
            fprintf(stdout, "%c", character);
        }
        offset++;
    }
    fprintf(stdout, "\n");
    fflush(stdout);

}