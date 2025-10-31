/*
============================================================================
Name : 32c.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to implement semaphore to protect any critical section.
               a. rewrite the ticket number creation program using semaphore
               b. protect shared memory from concurrent write access
               c. protect multiple pseudo resources ( may be two) using counting semaphore
               d. remove the created semaphore
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <unistd.h>

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

void sem_wait(int semid) {
    struct sembuf sb = {0, -1, 0};
    semop(semid, &sb, 1);
}

void sem_signal(int semid) {
    struct sembuf sb = {0, 1, 0};
    semop(semid, &sb, 1);
}

int main() {
    key_t key = ftok(".", 'P');
    int semid = semget(key, 1, IPC_CREAT | 0666);

    union semun arg;
    arg.val = 2; // two printers available
    semctl(semid, 0, SETVAL, arg);

    printf("Process %d waiting for printer...\n", getpid());
    sem_wait(semid);

    printf("Process %d is using a printer.\n", getpid());
    sleep(3); // simulate printing
    printf("Process %d finished printing.\n", getpid());

    sem_signal(semid);
    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q32$ gcc q32c.c -o q32c.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q32$ ./q32c.out
Process 12717 waiting for printer...
Process 12717 is using a printer.
Process 12717 finished printing.

============================================================================
*/