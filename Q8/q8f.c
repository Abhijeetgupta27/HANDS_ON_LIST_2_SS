/*
============================================================================
Name : 8f.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a separate program using signal system call to catch the following signals.
                f. SIGVTALRM (use setitimer system call)
Date: 26th September 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGVTALRM using setitimer\n");
}

int main() {
    signal(SIGVTALRM, handler);

    struct itimerval timer;
    timer.it_value.tv_sec = 1;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 1;
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_VIRTUAL, &timer, NULL);

    while (1) {
        // CPU busy work
    }

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ g++ q8f.c -o q8f.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ ./q8f.out
Caught SIGVTALRM using setitimer
Caught SIGVTALRM using setitimer
Caught SIGVTALRM using setitimer
Caught SIGVTALRM using setitimer

============================================================================
*/