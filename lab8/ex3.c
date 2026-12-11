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

Each task corresponds to a thread.
Each thread is (re-)created and destroyed at each iteration of the principal cycle.
Semaphores are implemented by means of the POSIX library, and types/functions sem_*.
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define STARTING_THREADS 3

sem_t s1, s2, s3;

void * routine_b();
void * routine_c();
void * routine_d();
void * routine_e();
void * routine_f();
void * routine_g();
void * routine_h();
void loop();

int main(int argc, char *argv[]){
      
    while(true){
        loop();
    }

    return 0;
}

void * routine_b(){
    sem_wait(&s1);
    printf("Whatever B needs to do\n");
    sem_post(&s1);

    pthread_exit(NULL);
    return NULL;
}

void * routine_c(){
    sem_wait(&s1);
    printf("Whatever C needs to do\n");
    sem_post(&s1);

    pthread_t E, F, G;
    pthread_create(&E, NULL, (void *) &routine_e, NULL);
    pthread_create(&F, NULL, (void *) &routine_f, NULL);

    pthread_join(E, NULL);
    pthread_join(F, NULL);

    sem_wait(&s3);
    pthread_create(&G, NULL, (void *) routine_g, NULL);
    sem_post(&s3);

    pthread_exit(NULL);
    return NULL;
}

void * routine_d() {
    sem_wait(&s1);
    printf("Whatever D needs to do\n");
    sem_post(&s1);

    pthread_t H;
    pthread_create(&H, NULL, (void *) &routine_h, NULL);

    pthread_exit(NULL);
    return NULL;
}

void * routine_e(){
    sem_wait(&s2);
    printf("Whatever E needs to do\n");
    sem_post(&s2);

    pthread_exit(NULL);
    return NULL;
}

void * routine_f(){
    sem_wait(&s2);
    printf("Whatever F needs to do\n");
    sem_post(&s2);

    pthread_exit(NULL);
    return NULL;
}

void * routine_h(){
    sem_wait(&s3);
    printf("Whatever H needs to do\n");
    sem_post(&s3);

    pthread_exit(NULL);
    return NULL;
}

void * routine_g(){
    sem_wait(&s3);
    printf("Whatever G needs to do\n");
    sem_post(&s3);

    pthread_exit(NULL);
    return NULL;
}

void loop(){
    sem_init(&s1, 0, 1);
    sem_init(&s2, 0, 1);
    sem_init(&s3, 0, 1);

    sem_wait(&s1);
    printf("Whatever A needs to do\n");
    sem_post(&s1);

    pthread_t threads[STARTING_THREADS];

    pthread_create( &threads[0], NULL, (void *) &routine_b, NULL);

    pthread_create( &threads[1], NULL, (void *) &routine_c, NULL);

    pthread_create( &threads[2], NULL, (void *) &routine_d, NULL); 


    for(size_t i = 0; i < STARTING_THREADS; i++){
        pthread_join(threads[i], NULL);
    }

    sem_wait(&s1);
    sem_wait(&s2);
    sem_wait(&s3);

    printf("Whatever I needs to do\n");

    sem_destroy(&s1);
    sem_destroy(&s2);
    sem_destroy(&s3);
}