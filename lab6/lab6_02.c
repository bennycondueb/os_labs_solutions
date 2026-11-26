/*
Exercise text taken from: https://www.skenz.it/os/lab06

Implement a concurrent program with n threads_args that sorts an input file. 
The program must proceed in parallel on different files, according to the following specifications.

The program (which name pgrm) receives 3 parameters from command line

pgrm n strA strB
where:

n is an integer value
strA is a string that identifies the name of n input files of name 'strA1.txt, strA2.txt, …, strAn.txt'
strB is a string that identifies the name of n output files of name 'strB1.txt, strB2.txt, …, strBn.txt'
The input files strA contain:

in the first row, the number of integer numbers stored in the lines following the first
in the following rows, the integer numbers.
The following is an example of correct file:

5
102
99
34
234
25
The program, after the generation of the n names of the two input and output files, activates n threads_args.

Each thread:

reads from “its” input files the integer vector
sorts (with a sorting algorithm of your choice) the vector with a numeric sort, and in an increasing order
saves the result in “its” corresponding output file
Note that the program implements the following precedence graph:

    Mi---------
    /\        |  
   /  \       |
  R1    R2   ...
  |     |
  O1    O2   ...
  |     |
  W1    W2   ...
   \  /
    \/        |
    Mf---------
where:

Mi and Mf are the initial and final operations of the main
The flows Ri, Oi and Wi represent the execution of the threads_args, each of which
read its input file (Ri)
sort it (Oi)
save it in its output file (Wi).

*/

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ADDED_CHARS 6
#define BUFFER_SIZE 100
#define PARAMETERS 4
#define THREAD_ARGS 2

/*
Prof. suggested to always use struct to pass arguments to threads
*/
typedef struct thread_argument_struct{
    char *input_filename;
    char *ouput_filename;
} thread_argument_st;

void malloc_handler(void *);
void* thread_routine(void *);

int main(int argc, char *argv[]) {
    // Variable declarations + malloc handling
    if (argc != PARAMETERS) {
        fprintf(stderr, "TROUBLE! \n Wrong Parameters Number!\n");
        return 1;
    }

    int n = atoi(argv[1]), thread_creation;

    // strA1.txt, strA2.txt, ...
    char *input_name = strdup(argv[2]);
    malloc_handler(input_name);

    // strB1.txt, strB2.txt, ...
    char *output_name = strdup(argv[3]);
    malloc_handler(output_name);

    char **input_filenames = (char **) malloc( sizeof(char *) * n);
    malloc_handler(input_filenames);

    char **output_filenames = (char **) malloc( sizeof(char *) * n);
    malloc_handler(output_filenames);

    // "creating" and saving I/O files
    for (size_t i = 0; i < n; i++) {
        input_filenames[i] = (char *) calloc(strlen(input_name) + ADDED_CHARS, sizeof(char));
        malloc_handler(input_filenames[i]);

        char position[2] = {'1' + i, '\0'};
        strcat(input_filenames[i], input_name);
        strcat(input_filenames[i], position);
        strcat(input_filenames[i], ".txt");
    }

    for (size_t i = 0; i < n; i++) {
        output_filenames[i] = (char *) calloc(strlen(output_name) + ADDED_CHARS, sizeof(char));
        malloc_handler(output_filenames[i]);

        char position[2] = {'1' + i, '\0'};
        strcat(output_filenames[i], output_name);
        strcat(output_filenames[i], position);
        strcat(output_filenames[i], ".txt");
    }

    // creating threads arguments structs and then threads
    thread_argument_st *threads_args = ( thread_argument_st * ) malloc(sizeof(thread_argument_st) * n);
    malloc_handler(threads_args);

    pthread_t *threads = (pthread_t *) malloc(sizeof(pthread_t) * n);
    malloc_handler(threads);

    for (size_t i = 0; i < n; i++) {
        threads_args[i].input_filename = strdup(input_filenames[i]);
        threads_args[i].ouput_filename = strdup(output_filenames[i]);
    }

    // here the concurrent part
    for (size_t i = 0; i < n; i++) {
        thread_creation = pthread_create(&threads[i], NULL, thread_routine, &threads_args[i]);
        
        if (thread_creation) {
            fprintf(stderr, "Trouble with the thread!!\n");
            exit(1);
        }
    }

    // this is the "join all"
    for (size_t i = 0; i < n; i++) {
        pthread_join(threads[i], NULL);
    }

    // freeing
    free(input_name);
    free(output_name);
    for(size_t i = 0; i < n; i++) {
        free(input_filenames[i]);
        free(output_filenames[i]);
        free(threads_args[i].input_filename);
        free(threads_args[i].ouput_filename);
    }
    free(input_filenames);
    free(output_filenames);
    free(threads_args);
    free(threads);

    return 0;
}

// simple helper to avoid these lines over and over
void malloc_handler(void *arg) {
    if (arg == NULL){
        fprintf(stderr, "Trouble with the malloc!\n");
        exit(1);
    }
}

// does what requested by the exercise
void* thread_routine(void * arguments){
    // variable declaration
    int n, index = -1, *vet, tmp; 
    char buffer[BUFFER_SIZE];
    FILE *fout = fopen(((thread_argument_st *) arguments)->ouput_filename, "w");
    FILE *fin = fopen(((thread_argument_st *) arguments)->input_filename, "r");

    // file reading
    while (fgets(buffer, BUFFER_SIZE, fin) != NULL) {
        if (index == -1) {
            n = atoi(buffer);

            vet = (int *) malloc(sizeof(int) * n);
            malloc_handler(vet);
        }
        else {
            vet[index] = atoi(buffer);
        }

        index++;
    }

    // sorting -> stupid 
    for (size_t i = 0; i < n; i++) {
        for (size_t j = i + 1; j < n; j++) {
            if (vet[i] > vet[j]) { // basic swapping
                tmp = vet[i];
                vet[i] = vet[j];
                vet[j] = tmp;
            }
        }
    }

    // priting 
    fprintf(fout, "%d\n", n);
    for (size_t i = 0; i < n; i++) 
        fprintf(fout, "%d\n", vet[i]);

    //thread closing
    free(vet);
    fclose(fin);
    fclose(fout);
    return NULL;
}
