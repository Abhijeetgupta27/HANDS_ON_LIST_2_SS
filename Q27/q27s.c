/*
============================================================================
Name : 27s.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to receive messages from the message queue.
                a. with 0 as a flag
                b. with IPC_NOWAIT as a flag
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key;
    int msgid;
    struct msg_buffer message;

    // Generate unique key
    key = ftok("progfile", 65);

    // Create message queue
    msgid = msgget(key, 0666 | IPC_CREAT);

    message.msg_type = 1; // Type 1
    strcpy(message.msg_text, "Hello Abhijeet from Sender!");

    // Send message
    if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    printf("Sender: Message sent: %s\n", message.msg_text);
    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q27$ gcc q27s.c -o q27s.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q27$ gcc q27r.c -o q27r.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q27$ ./q27s.out
Sender: Message sent: Hello Abhijeet from Sender!
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q27$ ./q27r.out
Receiver: Waiting for message (blocking, flag = 0)...
Receiver: Message received (blocking): Hello Abhijeet from Sender!
Receiver: Trying to receive with IPC_NOWAIT...
msgrcv (IPC_NOWAIT): No message of desired type

============================================================================
*/