/*
============================================================================
Name : 1a.c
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

// Signal handler for alarm
void handler(int signum) {
    printf("Timer expired! Signal received: %d\n", signum);
}

int main() {
    struct itimerval timer;

    // Install signal handler
    signal(SIGALRM, handler);

    // Set timer: first expiry after 10 sec, repeat every 10 sec
    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 0;

    // Start timer
    setitimer(ITIMER_REAL, &timer, NULL);

    // Keep process running
    while (1) {
        printf("Hello Abhi! \n");
        sleep(1);
    }

    return 0;
}


/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q1$ gcc q1.c -o q1.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q1$ ./q1.out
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
Timer expired! Signal received: 14
============================================================================
*/