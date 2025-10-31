/*
============================================================================
Name : 26.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to send messages to the message queue. Check $ipcs -q
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define message buffer structure
struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key;
    int msqid;
    struct msg_buffer message;

    // Generate same key as in Q25 (important!)
    key = ftok(".", 'M');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Connect to existing queue (created by Q25 or auto-create if missing)
    msqid = msgget(key, 0666 | IPC_CREAT);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Enter a message to send: ");
    fgets(message.msg_text, sizeof(message.msg_text), stdin);
    message.msg_type = 1;  // message type must be > 0

    // Send message to queue
    if (msgsnd(msqid, &message, strlen(message.msg_text) + 1, 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    printf("Message sent successfully to queue (msqid = %d)\n", msqid);
    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q26$ g++ q26.c -o q26.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q26$ ./q26.out
Enter a message to send: Hello Abhi!
Message sent successfully to queue (msqid = 2)
============================================================================
*/