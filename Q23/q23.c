/*
============================================================================
Name : 23.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to print the maximum number of files can be 
             opened within a process and size of a pipe (circular buffer).
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
#include <fcntl.h>

int main() {
    struct rlimit rl;
    int pipefd[2];

    // Get maximum number of open files per process
    if (getrlimit(RLIMIT_NOFILE, &rl) == 0) {
        printf("Maximum number of files that can be opened in this process: %ld\n", (long)rl.rlim_cur);
    } else {
        perror("getrlimit");
        exit(1);
    }

    // Create a pipe
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }

    // Get pipe size using fcntl
    int pipe_size = fcntl(pipefd[0], F_GETPIPE_SZ);
    if (pipe_size == -1) {
        perror("fcntl");
        exit(1);
    }
    printf("Size of the pipe (circular buffer): %d bytes\n", pipe_size);

    close(pipefd[0]);
    close(pipefd[1]);

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q23$ g++ q23.c -o q23.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q23$ ./q23.out
Maximum number of files that can be opened in this process: 1073741816
Size of the pipe (circular buffer): 65536 bytes

============================================================================
*/