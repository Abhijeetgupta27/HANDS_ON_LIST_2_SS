/*
============================================================================
Name : 29.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to remove the message queue.
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key;
    int msqid;

    // Generate the same key (same directory + project id char)
    key = ftok(".", 'M');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Try to access existing message queue
    msqid = msgget(key, 0666);
    if (msqid == -1) {
        printf("No message queue found for this key.\n");
        exit(0);
    }

    // Remove the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl (remove)");
        exit(1);
    }

    printf("✅ Message queue with id %d removed successfully.\n", msqid);

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q29$ g++ q29.c -o q29.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q29$ ./q29.out
No message queue found for this key.

============================================================================
*/