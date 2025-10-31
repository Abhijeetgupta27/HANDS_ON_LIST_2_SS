/*
============================================================================
Name : 32b.c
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
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>

#define SHM_SIZE 1024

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
    key_t key = ftok(".", 'S');
    int shmid = shmget(key, SHM_SIZE, IPC_CREAT | 0666);
    int semid = semget(key, 1, IPC_CREAT | 0666);

    union semun arg;
    arg.val = 1;
    semctl(semid, 0, SETVAL, arg);

    char *data = (char *) shmat(shmid, NULL, 0);

    sem_wait(semid);
    sprintf(data, "Written by PID %d", getpid());
    printf("Process %d wrote to shared memory.\n", getpid());
    sleep(2); // simulate long write
    sem_signal(semid);

    shmdt(data);
    return 0;
}
/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q32$ gcc q32b.c -o q32b.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q32$ ./q32b.out
Process 12438 wrote to shared memory.

============================================================================
*/