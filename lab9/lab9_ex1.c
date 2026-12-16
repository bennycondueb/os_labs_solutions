/*
Exercise text taken from: https://www.skenz.it/os/lab09

Exercise 01: concurrent programs with semaphores
A file contains a text in the ASCII format with indefinite length, but its lines have a maximum length of 100 characters.

Write a multi-threads concurrent program that:

receives in the command line two strings. The first specifies the name of an input file. 
The second specifies the name of an output file. The input file contains the text previously specified.
executes 3 threads:
the first thread reads lines from the input file (one at a time)
the second thread inverts the content of a line (the last character becomes the first and vice versa),
and transforms all the literal characters in uppercase
the third thread saves each line transformed by the second thread in the output file (sequentially)
All three threads are cyclic and they must be created only one time. 
When the first thread identifies the end of the file, it must allow the second and third thread an ordered termination,
and it terminates itself.
To synchronize threads use the semaphoric primitives sem_*.
*/

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_LENGTH 100

typedef struct thread_data_s {
    FILE *inputFile;
    FILE *outputFile;
    pthread_t *reader, *writer, *inverter;
} thread_data_t;

sem_t sem_read, sem_invert, sem_write;
char *buffer;
int initial_reading = 1;

void *routine_reader( thread_data_t* );
void *routine_inverter( thread_data_t* );
void *routine_writer( thread_data_t* );
void swap_chars(char *, char *);

int main(int argc, char *argv[]){
    if (argc != 3) {
        printf("Usage: ./program inputFile outputFile!\n");
        exit(1);
    }

    FILE *fin = fopen(argv[1], "r");
    FILE *fout = fopen(argv[2], "w");
    buffer = (char *) malloc(sizeof(char) * MAX_LENGTH);

    if (fin == NULL || fout == NULL || buffer == NULL) {
        printf("Trouble opening the file!!\n");
        exit(2);
    }

    pthread_t reader, writer, inverter;
    thread_data_t data_to_pass;
    data_to_pass.inputFile = fin;
    data_to_pass.outputFile = fout;
    data_to_pass.reader = &reader;
    data_to_pass.writer = &writer;
    data_to_pass.inverter = &inverter;

    sem_init(&sem_read, 0, 0);
    sem_init(&sem_invert, 0, 0);
    sem_init(&sem_write, 0, 0);

    pthread_create(&reader, NULL, (void *) &routine_reader, &data_to_pass);
    pthread_create(&inverter, NULL, (void *) &routine_inverter, &data_to_pass);
    pthread_create(&writer, NULL, (void *) &routine_writer, &data_to_pass);

    sem_post(&sem_read);

    // recall the text that asks to terminate the other two by the reader
    pthread_join(reader, NULL); 

    sem_close(&sem_read);
    sem_close(&sem_write);
    sem_close(&sem_invert);
    return 0;
}

void *routine_reader(thread_data_t* data){
    int check;
    size_t size_getline = MAX_LENGTH;

    while (true) {
        sem_wait(&sem_read);

        check = getline(&buffer, &size_getline, data->inputFile);
        if (check == -1) {
            pthread_cancel(*data->writer);
            pthread_cancel(*data->inverter);
            pthread_exit(NULL);
        }

        sem_post(&sem_invert);
    }
    
    return NULL;
}
void *routine_inverter(thread_data_t* data){
    while (true) {
        sem_wait(&sem_invert);
        
        for (size_t i = 0, j = strlen(buffer) - 2; i < j; i++, j--) {
            swap_chars(&buffer[i], &buffer[j]);
        }

        sem_post(&sem_write);
    }
    
    return NULL;
}
void *routine_writer( thread_data_t* data){

    while (true) {
        sem_wait(&sem_write);

        fprintf(data->outputFile, "%s", buffer);

        sem_post(&sem_read);
    }

    return NULL;
}

void swap_chars(char *c1, char *c2) {
    char tmp1 = *c1, tmp2 = *c2;

    if (isalpha(tmp1)) tmp1=toupper(tmp1);
    if (isalpha(tmp2)) tmp2=toupper(tmp2);

    *c1 = tmp2;
    *c2 = tmp1;
}