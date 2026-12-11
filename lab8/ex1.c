/*
Exercise text taken from: https://www.skenz.it/os/lab08

Suppose to have in substitution of the function test-and-set and 
of the functionswap, the following atomic function:

int atomicIncrement (int *var) {
  int tmp = *var;
  *var = tmp + 1;
  return (tmp);
}
Use this function to write the functions init, lock, and unlock
to insert in the reservation code and in the release code of a critical section.

Suggestion:
Use two global variables ticketNumber and turnNumber.
The first indicates the reservation order to enter the critical section,
and the second manages the turn for accessing the critical section.
Manage these variables through the functions init, lock, and unlock.
*/

#include <stdio.h>
#include <stdlib.h>

int *ticketNumber, *turnNumber;

int atomicIncrement (int *);

// initializes the counter ticketNumber
void init(int , int);

// locks the turnNumber if ticketNumber is the correct one
void lock();

// releases the turnNumber
void unlock();

int main(int argc, char *argv[]){
    // we initialize with no tickets and no turns
    init(0, 0);
  
    printf("Before Locking:\n Next in Queue %d \t Currently Executing %d\n", *ticketNumber, *turnNumber);

    // we lock ourselves until our spot
    lock();

    // critical section 
    printf("Critical Section:\n Next in Queue %d \t Currently Executing %d\n", *ticketNumber, *turnNumber);

    // we unlock others
    unlock();

    printf("After Locking:\n Next in Queue %d \t Currently Executing %d\n", *ticketNumber, *turnNumber);

    return 0;
}

int atomicIncrement (int *var) {
  int tmp = *var;
  *var = tmp + 1;
  return (tmp);
}

void init(int tickets, int turn) {
    ticketNumber = (int *) malloc(sizeof(int));
    turnNumber = (int *) malloc(sizeof(int));
    *ticketNumber = tickets;
    *turnNumber = turn;
}

void lock(){
    // we reserve our spot by incrementing the ticketNumber
    int reservedSpot = atomicIncrement(ticketNumber);

    // we are locked until we can access the CS
    while ( *turnNumber != reservedSpot );
}

// to unlock others to access the CS, we increase the 
// turnNumber
void unlock(){
    atomicIncrement(turnNumber);
}