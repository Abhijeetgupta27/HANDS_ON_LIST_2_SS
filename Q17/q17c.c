/*
============================================================================
Name : 17c.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to execute ls -l | wc.
              c. use fcntl
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

int main() {
    int fd[2];
    pipe(fd);

    pid_t pid1 = fork();
    if (pid1 == 0) {
        close(fd[0]);
        int newfd = fcntl(fd[1], F_DUPFD, 1); // duplicate fd[1] to >=1 (stdout)
        if (newfd != STDOUT_FILENO) {
            dup2(newfd, STDOUT_FILENO);
            close(newfd);
        }
        close(fd[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        close(fd[1]);
        int newfd = fcntl(fd[0], F_DUPFD, 0); // duplicate fd[0] to >=0 (stdin)
        if (newfd != STDIN_FILENO) {
            dup2(newfd, STDIN_FILENO);
            close(newfd);
        }
        close(fd[0]);
        execlp("wc", "wc", NULL);
        perror("execlp wc");
        exit(1);
    }

    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q17$ g++ q17c.c -o q17c.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q17$ ./q17c.out
      7      56     357

============================================================================
*/