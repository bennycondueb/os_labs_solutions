/*
Exercise text taken from: https://www.skenz.it/os/lab09

A binary files contains triplets of numbers
c x n
that individuate the monomial c*x^n, where c and x are real values (float) and n is an integer value (int).

Fon instance, the triplet
1.0 2.0 3 indicates the monomial 1.0*2.0^3, which is equal to the value 8.0.

Triplets have to be considered in groups of 3. Each triplet belongs to the same monimial.

Write a multi-thread program that:

receives from the command line a string. This string specifies the name of an input file
containing the previous specified records,but in binary format.
executes 4 cyclic threads:
the first thread computes the first monomial of each polynomial.
the second thread computes the second monomial of each polynomial.
the third thread computes the third monomial of each polynomial.
the fourth thread computes the sum of the 3 monomials, and prints (in the screen) the value of the polynomial.
All the threads are cyclic, and read from the file only the information (monomials) of their competence 
(i.e., you must avoid that the first 3 threads read the whole input file).

Assume that does not exist mathematical operation beyond the 4 main ones. In other words, all the threads compute the monomials:

c * x^n
using the multiplication

c * x * x * x * x ... n times.
The 4 threads terminate in an ordered way, when the end of the file is reached.
The main thread waits for the 4 executed threads, and then it ends itself.

The input file can be assumed correct, but if the number of monomials stored in the file it is not multiple of 3,
the value of the missing monomials is equal to 0.

Suggestions:

Write a program/function to convert between the ASCII format and the binary format, 
and if it is necessary (for verification) a program/function that performs the conversion in the opposite direction.
The conversion is done with serialization.
Use the fscanf/fprintf primitives to read/write (on the binary file).
Each thread can make use of the lseek system call to perform the read of only the data related to the correct monomial.
*/

#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <semaphore.h>
#include <pthread.h>

#define READINGS_PER_NUMBER 1
#define MONOMIAL_COMPONENTS 3 

typedef struct thread_data_s {
    FILE *fin;
    off_t *read_offset;
    float *first_monomial;
    float *second_monomial;
    float *third_monomial;
} thread_data_t;

float compute_monomial(FILE *);
void *first_routine(thread_data_t *);
void *second_routine(thread_data_t *);
void *third_routine(thread_data_t *);
void *fourth_routine(thread_data_t *);

sem_t s1, s2, s3, s4;

int main(int argc, char *argv[]){
    FILE *fin;
    pthread_t t1, t2, t3, t4;
    thread_data_t data_to_pass;

    fin = fopen(argv[1], "rb");
    if (fin == NULL) {
        fprintf(stderr, "Troubles opening the file!!\n");
        exit(1);
    }

    *(data_to_pass.first_monomial) = 0.0;
    *(data_to_pass.second_monomial) = 0.0;
    *(data_to_pass.third_monomial) = 0.0;
    *(data_to_pass.read_offset) = 0;

    sem_init(&s1, 0, 0);
    sem_init(&s2, 0, 0);
    sem_init(&s3, 0, 0);
    sem_init(&s4, 0, 0);

    pthread_create(&t1, NULL, (void *) first_routine, &data_to_pass);
    pthread_create(&t2, NULL, (void *) second_routine, &data_to_pass);
    pthread_create(&t3, NULL, (void *) third_routine, &data_to_pass);
    pthread_create(&t4, NULL, (void *) fourth_routine, &data_to_pass);

    sem_post(&s1);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);

    return 0;
}

float compute_monomial(FILE *fin){
    float a, b, c, intermediate = 1;

    if (fread(&a, sizeof(float), READINGS_PER_NUMBER, fin) != sizeof(float) && feof(fin)) {
        a = b = c = 0.0;
    }
    else {
        fread(&a, sizeof(float), READINGS_PER_NUMBER, fin);
        fread(&b, sizeof(float), READINGS_PER_NUMBER, fin);
        fread(&c, sizeof(float), READINGS_PER_NUMBER, fin);

        for(size_t i = 0; i < c; i++){
            intermediate *= b;
        }
    }
    
    return intermediate * a;
}

void *first_routine(thread_data_t *thread_data){
    float monomial_value;
    
    sem_wait(&s1);
    
    //TODO: check feof
    //fseek(thread_data->fin, *(thread_data->read_offset), SEEK_SET);
    monomial_value = compute_monomial(thread_data->fin);
    *(thread_data->read_offset) += sizeof(float) * MONOMIAL_COMPONENTS;
    *(thread_data->first_monomial) = monomial_value;

    sem_post(&s2);
}

void *second_routine(thread_data_t *thread_data){
    float monomial_value;    
    
    sem_wait(&s2);

    //fseek(thread_data->fin, *(thread_data->read_offset), SEEK_SET);
    monomial_value = compute_monomial(thread_data->fin);
    *(thread_data->read_offset) += sizeof(float) * MONOMIAL_COMPONENTS;
    *(thread_data->second_monomial) = monomial_value;

    sem_post(&s3);
}

void *third_routine(thread_data_t *thread_data){
    float monomial_value;

    sem_wait(&s3);

    //fseek(thread_data->fin, *(thread_data->read_offset), SEEK_SET);
    monomial_value = compute_monomial(thread_data->fin);
    *(thread_data->read_offset) += sizeof(float) * MONOMIAL_COMPONENTS;
    *(thread_data->third_monomial) = monomial_value;

    sem_post(&s4);
}

void *fourth_routine(thread_data_t *thread_data){
    float monomial_value = 0.0;

    sem_wait(&s4);

    monomial_value += *(thread_data->first_monomial);
    monomial_value += *(thread_data->second_monomial);
    monomial_value += *(thread_data->third_monomial);

    fprintf(stdout, "Polynomial Sum: %f\n", monomial_value);

    sem_post(&s1);
}
