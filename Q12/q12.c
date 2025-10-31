/*
============================================================================
Name : 12.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a program to create an orphan process. Use kill system call to send SIGKILL signal to
the parent process from the child process.
Date: 25th September 2025
============================================================================
*/

// orphan_example.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <errno.h>

int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        /* Parent process */
        printf("Parent: my PID = %d, child PID = %d\n", getpid(), pid);
        /* Parent sleeps in a loop so we can observe it being killed */
        for (int i = 1; i <= 30; ++i) {
            printf("Parent: alive (tick %d)\n", i);
            sleep(1);
        }
        printf("Parent: finished normally (this line won't print if killed)\n");
        exit(EXIT_SUCCESS);
    } else {
        /* Child process */
        printf("Child: my PID = %d, my parent's PID = %d\n", getpid(), getppid());
        sleep(2); // give parent time to start and print

        pid_t ppid_before = getppid();
        printf("Child: sending SIGKILL to parent (pid %d)\n", ppid_before);

        if (kill(ppid_before, SIGKILL) == -1) {
            perror("kill failed");
        } else {
            printf("Child: kill() returned success\n");
        }

        /* Give kernel a moment to reparent child */
        sleep(1);

        printf("Child: after kill, current parent PID = %d\n", getppid());
        printf("Child: now I'm orphaned (reparented). I'll wait a little and then exit.\n");

        sleep(3); // simulate some work as an orphan
        printf("Child: exiting now.\n");
        exit(EXIT_SUCCESS);
    }
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q12$ gcc q12.c -o q12.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q12$ ./q12.out
Parent: my PID = 24665, child PID = 24666
Parent: alive (tick 1)
Child: my PID = 24666, my parent's PID = 24665
Parent: alive (tick 2)
Child: sending SIGKILL to parent (pid 24665)
Parent: alive (tick 3)
Child: kill() returned success
Killed
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q12$ Child: after kill, current parent PID = 2340
Child: now I'm orphaned (reparented). I'll wait a little and then exit.
Child: exiting now.

============================================================================
*/