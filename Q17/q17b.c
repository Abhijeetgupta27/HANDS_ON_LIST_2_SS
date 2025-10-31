/*
============================================================================
Name : 17b.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to execute ls -l | wc.
              b. use dup2
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pipe(fd);

    pid_t pid1 = fork();
    if (pid1 == 0) {
        // ls -l
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO); // redirect stdout to pipe write end
        close(fd[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        // wc
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO); // redirect stdin to pipe read end
        close(fd[0]);
        execlp("wc", "wc", NULL);
        perror("execlp wc");
        exit(1);
    }

    // parent
    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q17$ g++ q17b.c -o q17b.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q17$ ./q17b.out
      5      38     241

============================================================================
*/