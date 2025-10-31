/*
============================================================================
Name : 24.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to create a message queue and print the key and
              message queue id.
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key;
    int msgid;

    // Generate a unique key using ftok
    key = ftok("q24.c", 65);   // file + project id
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Create message queue with read & write permissions
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Message Queue Key: %d\n", key);
    printf("Message Queue ID: %d\n", msgid);

    return 0;
}


/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q24$ g++ q24.c -o q24.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q24$ ./q24.out
Message Queue Key: 1090656810
Message Queue ID: 0

============================================================================
*/