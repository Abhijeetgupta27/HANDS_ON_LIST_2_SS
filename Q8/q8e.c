/*
============================================================================
Name : 8e.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a separate program using signal system call to catch the following signals.
                e. SIGALRM (use setitimer system call)
Date: 26th September 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGALRM using setitimer\n");
}

int main() {
    signal(SIGALRM, handler);

    struct itimerval timer;
    timer.it_value.tv_sec = 2;     // first trigger after 2 sec
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 2;  // repeat every 2 sec
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_REAL, &timer, NULL);

    while (1) {
        pause(); // wait for signal
    }

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ g++ q8e.c -o q8e.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ ./q8e.out
Caught SIGALRM using setitimer
Caught SIGALRM using setitimer
Caught SIGALRM using setitimer
Caught SIGALRM using setitimer
Caught SIGALRM using setitimer

============================================================================
*/