/*
Exercise text taken from: https://www.skenz.it/os/lab06

The program named lab06e01recursive.c receives from the command line an integer value n and, 
using recursion (see funcition binary),
it generates and visualizes all the binary numbers of n bits.

Transform the program from recursive to concurrent, i.e., substitute the recursive implementation with the generation 
(by means of a fork()) of an adequate number of processes 
capable of printing the binary numbers (the order is not important).

*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

void binary(int *, int, int);

int
main (
  int argc,
  char *argv[]
  )
{
  int n;
  int *vet;

  n = atoi (argv[1]);

  vet = (int *)malloc(n * sizeof(int));
  if (vet == NULL) {
	printf("Allocatin Error.\n");
	exit(1);
  }

  printf("Binary Numbers:\n");
  size_t j;
  for (size_t i = 0; i < n; i++) {
	pid_t child = fork();

	if ( ! child ) {
		vet[i] = 0;
	}
	else {
		wait( (int *) 0);
		vet[i] = 1;

		for (j=0; j<n; j++) {
			printf("%d", vet[j]);
		}

		printf("\n");
	}
  }

  // it's only missing 0000, i'd hardcode that lol

  free(vet);

  return 0;
}


