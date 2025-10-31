/*
============================================================================
Name : 28.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to receive messages from the message queue.
                a. with 0 as a flag
                b. with IPC_NOWAIT as a flag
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
    struct msqid_ds buf;

    // Generate key (same as existing queue)
    key = ftok(".", 'M');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Get existing queue
    msqid = msgget(key, 0666);  // do not create
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // Get current status
    if (msgctl(msqid, IPC_STAT, &buf) == -1) {
        perror("msgctl(IPC_STAT)");
        exit(1);
    }

    printf("Current permissions: %o\n", buf.msg_perm.mode & 0777);

    // Change permission (example: 0644)
    buf.msg_perm.mode = (buf.msg_perm.mode & ~0777) | 0644;

    // Apply new permissions
    if (msgctl(msqid, IPC_SET, &buf) == -1) {
        perror("msgctl(IPC_SET)");
        exit(1);
    }

    printf("Permissions updated successfully.\n");

    // Verify
    if (msgctl(msqid, IPC_STAT, &buf) == -1) {
        perror("msgctl(IPC_STAT)");
        exit(1);
    }

    printf("New permissions: %o\n", buf.msg_perm.mode & 0777);

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q28$ g++ q28.c -o q28.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q28$ ./q28.out
Current permissions: 666
Permissions updated successfully.
New permissions: 644
============================================================================
*/
