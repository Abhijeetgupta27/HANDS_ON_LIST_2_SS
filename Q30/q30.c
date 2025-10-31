/*
============================================================================
Name : 30.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to create a shared memory.
              a. write some data to the shared memory
              b. attach with O_RDONLY and check whether you are able to overwrite.
              c. detach the shared memory
              d. remove the shared memory
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_SIZE 1024  // size of shared memory segment

int main() {
    key_t key;
    int shmid;
    char *data;

    // 1. Generate a unique key
    key = ftok(".", 'S');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // 2. Create shared memory segment
    shmid = shmget(key, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }
    printf("Shared memory created with id: %d\n", shmid);

    // 3. Attach shared memory in read-write mode
    data = (char *) shmat(shmid, NULL, 0);
    if (data == (char *) -1) {
        perror("shmat");
        exit(1);
    }

    // Write some data
    strcpy(data, "Hello Abhijeet, this is shared memory IPC!");
    printf("Data written to shared memory: %s\n", data);

    // 4. Attach in read-only mode
    char *readonly_data = (char *) shmat(shmid, NULL, SHM_RDONLY);
    if (readonly_data == (char *) -1) {
        perror("shmat readonly");
        exit(1);
    }

    printf("Reading in O_RDONLY mode: %s\n", readonly_data);

    // Try to overwrite in read-only mode
    printf("Trying to overwrite in O_RDONLY mode...\n");
    // This will cause a segmentation fault if uncommented:
    // strcpy(readonly_data, "Overwrite attempt");  

    // 5. Detach both
    if (shmdt(data) == -1) {
        perror("shmdt");
    }
    if (shmdt(readonly_data) == -1) {
        perror("shmdt readonly");
    }
    printf("Shared memory detached successfully.\n");

    // 6. Remove the shared memory
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        exit(1);
    }
    printf("Shared memory removed successfully.\n");

    return 0;
}


/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q30$ gcc q30.c -o q30.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q30$ ./q30.out
Shared memory created with id: 0
Data written to shared memory: Hello Abhijeet, this is shared memory IPC!
Reading in O_RDONLY mode: Hello Abhijeet, this is shared memory IPC!
Trying to overwrite in O_RDONLY mode...
Shared memory detached successfully.
Shared memory removed successfully.

============================================================================
*/