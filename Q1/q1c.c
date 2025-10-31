/*
============================================================================
Name : 1c.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a separate program (for each time domain) to set a interval timer in 10sec and
                10micro second
              a. ITIMER_REAL
Date: 23rd September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

// Signal handler
void handler(int signum) {
    printf("Profiling timer expired! Signal received: %d\n", signum);
}

int main() {
    struct itimerval timer;

    // Attach handler for SIGPROF
    signal(SIGPROF, handler);

    // Set timer: first expiry after 10 sec, repeat every 10 sec
    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 0;

    // Start timer
    setitimer(ITIMER_PROF, &timer, NULL);

    // Work (both CPU + sleep for system calls)
    while (1) {
        printf("Hello Abhi! \n");
        sleep(1); // system call (kernel time included)
    }

    return 0;
}


/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q1$ gcc q1c.c -o q1c.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q1$ ./q1c.out
Hello Abhi! 
Hello Abhi! 
Hello Abhi! 
Hello Abhi! 
Hello Abhi! 
Hello Abhi! 
Hello Abhi! 
Hello Abhi! 
Hello Abhi! 
Hello Abhi! 
Hello Abhi! 
Hello Abhi! 
============================================================================
*/