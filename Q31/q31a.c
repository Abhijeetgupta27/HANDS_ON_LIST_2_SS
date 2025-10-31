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
    int val;                // value for SETVAL
    struct semid_ds *buf;   // buffer for IPC_STAT, IPC_SET
    unsigned short *array;  // array for GETALL, SETALL
};

int main() {
    key_t key;
    int semid;
    union semun arg;

    // 1. Generate a unique key
    key = ftok(".", 'B');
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
    printf("Binary semaphore created with id: %d\n", semid);

    // 3. Initialize semaphore value = 1
    arg.val = 1;
    if (semctl(semid, 0, SETVAL, arg) == -1) {
        perror("semctl SETVAL");
        exit(1);
    }

    printf("Binary semaphore initialized to 1.\n");
    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q31$ gcc q31a.c -o q31a.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q31$ ./q31a.out
Binary semaphore created with id: 0
Binary semaphore initialized to 1.

============================================================================
*/