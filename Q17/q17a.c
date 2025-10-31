/*
============================================================================
Name : 17a.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to execute ls -l | wc.
              a. use dup
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pipe(fd); // create pipe

    pid_t pid1 = fork();
    if (pid1 == 0) {
        // Child 1: executes "ls -l"
        close(fd[0]);          // Close read end
        dup(fd[1]);            // duplicate write end to stdout (fd=1)
        close(fd[1]);          // close original write end
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        // Child 2: executes "wc"
        close(fd[1]);          // Close write end
        dup(fd[0]);            // duplicate read end to stdin (fd=0)
        close(fd[0]);          // close original read end
        execlp("wc", "wc", NULL);
        perror("execlp wc");
        exit(1);
    }

    // Parent process
    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q17$ g++ q17a.c -o q17a.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q17$ ./q17a.out
total 20
-rw-rw-r-- 1 abhijeet abhijeet  1683 Sep 30 12:34 q17a.c
-rwxrwxr-x 1 abhijeet abhijeet 16368 Sep 30 12:35 q17a.out

============================================================================
*/