/*
============================================================================
Name : 18.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to find out total number of directories on the pwd.
             execute ls -l | grep ^d | wc ? Use only dup2.
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipe1[2]; // ls -> grep
    int pipe2[2]; // grep -> wc

    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("pipe");
        exit(1);
    }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        // Child 1: ls -l
        close(pipe1[0]);          // Close read end of pipe1
        dup2(pipe1[1], STDOUT_FILENO); // stdout -> pipe1 write end
        close(pipe1[1]);

        // Close unused pipe2
        close(pipe2[0]);
        close(pipe2[1]);

        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        // Child 2: grep ^d
        close(pipe1[1]);          // Close write end of pipe1
        dup2(pipe1[0], STDIN_FILENO);  // stdin <- pipe1 read end
        close(pipe1[0]);

        close(pipe2[0]);          // Close read end of pipe2
        dup2(pipe2[1], STDOUT_FILENO); // stdout -> pipe2 write end
        close(pipe2[1]);

        execlp("grep", "grep", "^d", NULL);
        perror("execlp grep");
        exit(1);
    }

    pid_t pid3 = fork();
    if (pid3 == 0) {
        // Child 3: wc -l
        close(pipe1[0]);
        close(pipe1[1]);
        close(pipe2[1]);          // Close write end of pipe2
        dup2(pipe2[0], STDIN_FILENO); // stdin <- pipe2 read end
        close(pipe2[0]);

        execlp("wc", "wc", "-l", NULL);
        perror("execlp wc");
        exit(1);
    }

    // Parent closes all ends
    close(pipe1[0]); close(pipe1[1]);
    close(pipe2[0]); close(pipe2[1]);

    // Wait for all children
    wait(NULL);
    wait(NULL);
    wait(NULL);

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q18$ gcc q18.c -o q18.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q18$ ./q18.out
2

============================================================================
*/