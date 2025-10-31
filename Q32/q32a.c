/*
============================================================================
Name : 32a.c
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
#include <fcntl.h>

// union semun is required for semctl
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

void sem_wait(int semid) {
    struct sembuf sb = {0, -1, 0}; // P operation
    semop(semid, &sb, 1);
}

void sem_signal(int semid) {
    struct sembuf sb = {0, 1, 0}; // V operation
    semop(semid, &sb, 1);
}

int main() {
    key_t key = ftok(".", 'T');
    int semid;
    union semun arg;

    semid = semget(key, 1, IPC_CREAT | 0666);
    arg.val = 1;
    semctl(semid, 0, SETVAL, arg);

    sem_wait(semid); // Enter CS

    int fd = open("ticket.txt", O_RDWR | O_CREAT, 0666);
    int ticket = 0;
    char buf[20];

    read(fd, buf, sizeof(buf));
    ticket = atoi(buf);
    lseek(fd, 0, SEEK_SET);

    ticket++;
    snprintf(buf,sizeof(buf), "%d", ticket);
    write(fd, buf, sizeof(buf));

    printf("Generated Ticket Number: %d\n", ticket);
    close(fd);

    sem_signal(semid); // Exit CS
    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q32$ gcc q32a.c -o q32a.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q32$ ./q32a.out
Generated Ticket Number: 1

============================================================================
*/