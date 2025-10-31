/*
============================================================================
Name : 16.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a program to send and receive data from parent to child 
              vice versa. Use two way communication.
Date: 27th September 2025
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int pipe1[2]; // parent -> child
    int pipe2[2]; // child -> parent
    pid_t pid;
    char parent_msg[] = "Hello from parent!";
    char child_msg[]  = "Hello from child!";
    char buffer[100];

    // Step 1: Create both pipes
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("pipe");
        exit(1);
    }

    // Step 2: Fork a child process
    pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid > 0) {
        // Parent process
        close(pipe1[0]); // Close read end of parent->child
        close(pipe2[1]); // Close write end of child->parent

        // Write to child
        write(pipe1[1], parent_msg, strlen(parent_msg)+1);

        // Read from child
        read(pipe2[0], buffer, sizeof(buffer));
        printf("Parent received: %s\n", buffer);

        // Close pipe ends
        close(pipe1[1]);
        close(pipe2[0]);

    } else {
        // Child process
        close(pipe1[1]); // Close write end of parent->child
        close(pipe2[0]); // Close read end of child->parent

        // Read from parent
        read(pipe1[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);

        // Write back to parent
        write(pipe2[1], child_msg, strlen(child_msg)+1);

        // Close pipe ends
        close(pipe1[0]);
        close(pipe2[1]);
    }

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q16$ g++ q16.c -o q16.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q16$ ./q16.out
Child received: Hello from parent!
Parent received: Hello from child!

============================================================================
*/