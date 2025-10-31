/*
============================================================================
Name : 25.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to print a message queue's (use msqid_ds and ipc_perm structures)
                a. access permission
                b. uid, gid
                c. time of last message sent and received
                d. time of last change in the message queue
                e. size of the queue
                f. number of messages in the queue
                g. maximum number of bytes allowed
                h. pid of the msgsnd and msgrcv
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>

int main() {
    key_t key;
    int msqid;
    struct msqid_ds buf;

    // Generate key using current directory
    key = ftok(".", 'M');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Create the message queue if it doesn’t exist
    msqid = msgget(key, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // Get info about the message queue
    if (msgctl(msqid, IPC_STAT, &buf) == -1) {
        perror("msgctl");
        exit(1);
    }

    printf("Message Queue ID: %d\n", msqid);
    printf("Access Permissions: %o\n", buf.msg_perm.mode);
    printf("UID: %d\n", buf.msg_perm.uid);
    printf("GID: %d\n", buf.msg_perm.gid);
    printf("Last msg sent time: %s", buf.msg_stime ? ctime(&buf.msg_stime) : "Not yet sent\n");
    printf("Last msg received time: %s", buf.msg_rtime ? ctime(&buf.msg_rtime) : "Not yet received\n");
    printf("Last change time: %s", ctime(&buf.msg_ctime));
    printf("Current number of bytes in queue: %lu\n", buf.__msg_cbytes);
    printf("Number of messages in queue: %lu\n", buf.msg_qnum);
    printf("Maximum bytes allowed: %lu\n", buf.msg_qbytes);
    printf("PID of last msgsnd: %d\n", buf.msg_lspid);
    printf("PID of last msgrcv: %d\n", buf.msg_lrpid);

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q25$ g++ q25.c -o q25.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q25$ ./q25.out
Message Queue ID: 1
Access Permissions: 666
UID: 1000
GID: 1000
Last msg sent time: Not yet sent
Last msg received time: Not yet received
Last change time: Tue Sep 30 23:53:59 2025
Current number of bytes in queue: 0
Number of messages in queue: 0
Maximum bytes allowed: 16384
PID of last msgsnd: 0
PID of last msgrcv: 0

============================================================================
*/