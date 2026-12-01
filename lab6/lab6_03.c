/*
Exercise text taken from: https://www.skenz.it/os/lab06

Modify the previous program in a way that the n sorted sequences (read from file)
are merged to generate a single ordered sequence.

More in detail:

each thread reads and sorts the data stored in a file
(but it does not write the results on an output file)
the main(), after executing the threads, waits for their termination, 
and after the termination of one of them, it starts the merging of the data just ordered with those merged previously
once all threads are terminated and all the sequences have been merged, 
the main stores the entire list of ordered data into a (single) output file.
The third command line parameter of the program indicates the name of the output file. 
For simplicity (to allocate the data structure) it is possible to suppose that all the files store 
the same number of values and, eventually, this number is known a priori.

Suggestions
Use a matrix to store the data read by the input files, and dedicate a row (or a column) to each file 
(or, alternatively, a vector of structures with a vector field).

Each thread manipulates exclusively its own row (or column) of the matrix (or element of the vector).

The main() perform the merge of the sequences sorted in pair:

at the termination of the first thread, it merges 0 (zero) data with n data
at the termination of the second thread, it merges n old data with n new data
at the termination of the third thread, it merges 2*n old data with n new data
…
The main() can make use of one or more support vector for the merging of the matrix data.

NOTE: I started by copy pasting the lab6_02 code and then modifying it accordingly

*/

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ADDED_CHARS 6
#define BUFFER_SIZE 100
#define PARAMETERS 3
#define THREAD_ARGS 2

/*
Prof. suggested to always use struct to pass arguments to threads
*/
typedef struct thread_argument_struct{
    char *input_filename;
    int number_vector[BUFFER_SIZE];
    size_t number_vector_size;
} thread_argument_st;

void bubble_sort(int *, size_t );
void malloc_handler(void *);
void* thread_routine(void *);

int main(int argc, char *argv[]) {
    // Variable declarations + malloc handling
    if (argc != PARAMETERS) {
        fprintf(stderr, "TROUBLE! \n Wrong Parameters Number!\n");
        return 1;
    }

    int n = atoi(argv[1]), thread_creation, total_numbers = 0, tmp;
    int *big_sequence;

    char *input_name = strdup(argv[2]); // strA1.txt, strA2.txt, ... 
    malloc_handler(input_name);

    char **input_filenames = (char **) malloc( sizeof(char *) * n);
    malloc_handler(input_filenames);

    // "creating" and saving I/O files
    for (size_t i = 0; i < n; i++) {
        input_filenames[i] = (char *) calloc(strlen(input_name) + ADDED_CHARS, sizeof(char));
        malloc_handler(input_filenames[i]);

        char position[2] = {'1' + i, '\0'};
        strcat(input_filenames[i], input_name);
        strcat(input_filenames[i], position);
        strcat(input_filenames[i], ".txt");
    }

    // creating threads arguments structs and then threads
    thread_argument_st *threads_args = ( thread_argument_st * ) malloc(sizeof(thread_argument_st) * n);
    malloc_handler(threads_args);

    pthread_t *threads = (pthread_t *) malloc(sizeof(pthread_t) * n);
    malloc_handler(threads);

    for (size_t i = 0; i < n; i++) {
        threads_args[i].input_filename = strdup(input_filenames[i]);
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
        
        // TODO: merging function
        if (i == 0) { // first sequence so we instatiate and merge
            total_numbers = threads_args[i].number_vector_size;
            big_sequence = (int *) malloc(sizeof(int) * total_numbers);
            malloc_handler(big_sequence);

            for (size_t j = 0; j < total_numbers; j++) {
                big_sequence[j] = threads_args[i].number_vector[j];
            }
        }
        else {
            tmp = total_numbers;
            total_numbers += threads_args[i].number_vector_size;
            big_sequence = (int *) realloc(big_sequence, sizeof(int) * total_numbers);

            for (size_t j = tmp; j < total_numbers; j++) {
                big_sequence[j] = threads_args[i].number_vector[j - tmp];
            }

            bubble_sort(big_sequence, total_numbers);
        }
    }

    // final output
    for (size_t i = 0; i < total_numbers; i++) 
        fprintf(stdout, "%d ", big_sequence[i]);

    fprintf(stdout, "\n");

    // freeing
    free(big_sequence);
    free(input_name);
    for(size_t i = 0; i < n; i++) {
        free(input_filenames[i]);
        free(threads_args[i].input_filename);
    }
    free(input_filenames);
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

    bubble_sort(vet, n);

    ((thread_argument_st *) arguments )->number_vector_size = (size_t) n;
    for (size_t i = 0; i < n; i++) {
        ( (thread_argument_st *) arguments )->number_vector[i] = vet[i];
    }

    //thread closing
    free(vet);
    fclose(fin);
    return NULL;
}

// in place stupid bubble sort
// if someone wanted to be more fancy, could've 
// joined the two array in a better way, but the outcome 
// is the same...
void bubble_sort(int *vector, size_t dimension){
    int tmp;
    for (size_t i = 0; i < dimension; i++) {
        for (size_t j = i + 1; j < dimension; j++) {
            if (vector[i] > vector[j]) { // basic swapping
                tmp = vector[i];
                vector[i] = vector[j];
                vector[j] = tmp;
            }
        }
    }
}
