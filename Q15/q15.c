/*
============================================================================
Name : 15.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a simple program to send some data from parent to the 
              child process.
Date: 27th September 2025
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int fd[2];
    pid_t pid;
    char write_msg[] = "Hello from parent!";
    char read_msg[100];

    // Step 1: Create the pipe
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    // Step 2: Create child process
    pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid > 0) {
        // Parent process
        close(fd[0]);  // Close unused read end
        write(fd[1], write_msg, strlen(write_msg)+1);  // Write to pipe
        close(fd[1]);  // Close write end after writing
    } else {
        // Child process
        close(fd[1]);  // Close unused write end
        read(fd[0], read_msg, sizeof(read_msg));      // Read from pipe
        printf("Child received: %s\n", read_msg);
        close(fd[0]);  // Close read end after reading
    }

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q15$ g++ q15.c -o q15.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q15$ ./q15.out
Child received: Hello from parent!

============================================================================
*/