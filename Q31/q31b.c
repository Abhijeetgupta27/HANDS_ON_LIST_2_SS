/*
============================================================================
Name : 31a.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to create a semaphore and initialize value to the semaphore.
              a. create a binary semaphore
              b. create a counting semaphore
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/types.h>

// union semun is required for semctl
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

int main() {
    key_t key;
    int semid;
    union semun arg;

    // 1. Generate key
    key = ftok(".", 'C');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // 2. Create semaphore set with 1 semaphore
    semid = semget(key, 1, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget");
        exit(1);
    }
    printf("Counting semaphore created with id: %d\n", semid);

    // 3. Initialize semaphore value = 5 (example: 5 resources)
    arg.val = 5;
    if (semctl(semid, 0, SETVAL, arg) == -1) {
        perror("semctl SETVAL");
        exit(1);
    }

    printf("Counting semaphore initialized to 5.\n");
    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q31$ gcc q31b.c -o q31.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q31$ ./q31.out
Counting semaphore created with id: 1
Counting semaphore initialized to 5.

============================================================================
*/