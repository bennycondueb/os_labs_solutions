/*
Exercise Text taken from: https://www.skenz.it/os/lab08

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

Each task corresponds to a thread.
Threads are all cyclic and they are created and destroyed only one time in the principal cycle.
Semaphores are implemented by means of the POSIX library, and types/functions sem_*.
*/

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define THREAD_AMOUNT 9

typedef struct thread_data_s {
    pthread_t *thread;
    char letter;
} thread_data_t;

sem_t s1, s2, s3, s4, s5, mutex_ef;

void * routine_a();
void * routine_b();
void * routine_c();
void * routine_d();
void * routine_e();
void * routine_f();
void * routine_g();
void * routine_h();
void * routine_i();

int main(int argc, char *argv[]){
    size_t create_threads = 1;
    thread_data_t *threads = (thread_data_t *) malloc(sizeof(thread_data_t) * THREAD_AMOUNT);

    if (threads == NULL) {
        printf("PROBLEMS WITH THE MALLOC!\n");
        exit(1);
    }

    for (size_t i = 0; i < THREAD_AMOUNT; i++){
        threads[i].thread = (pthread_t *) malloc(sizeof(pthread_t *));
        threads[i].letter = 'A' + i;
    }

    sem_init(&s1, 0, 1);
    sem_init(&s2, 0, 0);
    sem_init(&s3, 0, -2);
    sem_init(&s4, 0, -1);
    sem_init(&s5, 0, -1);
    sem_init(&mutex_ef, 0, 1);

    // looping
    while(true) {
        if (create_threads){
        pthread_create(threads[0].thread, NULL, (void *) &routine_a, NULL);
        pthread_create(threads[1].thread, NULL, (void *) &routine_b, NULL);
        pthread_create(threads[2].thread, NULL, (void *) &routine_c, NULL);
        pthread_create(threads[3].thread, NULL, (void *) &routine_d, NULL);
        pthread_create(threads[4].thread, NULL, (void *) &routine_e, NULL);
        pthread_create(threads[5].thread, NULL, (void *) &routine_f, NULL);
        pthread_create(threads[6].thread, NULL, (void *) &routine_g, NULL);
        pthread_create(threads[7].thread, NULL, (void *) &routine_h, NULL);
        pthread_create(threads[8].thread, NULL, (void *) &routine_i, NULL);
        }
    }

    create_threads = 0;

    return 0;
}

void * routine_a(){
    while (true) {
        sem_wait(&s1);
        printf("Whatever A needs to do\n");

        sem_init(&s5, 0, -1);
        sem_post(&s2);
    }
    return NULL;
}

void * routine_b(){
    while (true){
        sem_wait(&s2);
        printf("Whatever B needs to do\n");

        sem_post(&s2);
        sem_post(&s3);
    }
    return NULL;
}

void * routine_c(){
    while (true){
        sem_wait(&s2);
        printf("Whatever C needs to do\n");

        sem_post(&s2);
        sem_post(&s3);
    }
    return NULL;
}

void * routine_d(){
    while (true){
        sem_wait(&s2);
        printf("Whatever D needs to do\n");

        sem_post(&s3);
    }
    return NULL;
}

void * routine_e(){
    while(true) {
        sem_wait(&s3);
        sem_wait(&mutex_ef);

        printf("Whatever E needs to do\n");

        sem_post(&mutex_ef);
        sem_post(&s3);
        sem_post(&s4);
    }
    return NULL;
}
void * routine_f(){
    while(true) {
        sem_wait(&s3);
        sem_wait(&mutex_ef);

        printf("Whatever F needs to do\n");
        
        sem_post(&mutex_ef);
        sem_post(&s4);
    }
    return NULL;
}
void * routine_g(){
    while(true) {
        sem_wait(&s4);
        printf("Whatever G needs to do\n");
        
        sem_post(&s4);
        sem_post(&s5);
    }
    return NULL;
}
void * routine_h(){
    while(true) {
        sem_wait(&s4);
        printf("Whatever H needs to do\n");
        
        sem_init(&s3, 0, -2);
        sem_post(&s5);
    }
    return NULL;
}
void * routine_i(){
    while (true) {
        sem_wait(&s5);
        printf("Whatever I needs to do\n");

        sem_init(&s4, 0, -1);
        sem_post(&s1);
    }
    return NULL;
}