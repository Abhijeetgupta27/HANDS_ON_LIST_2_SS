/*
============================================================================
Name : 1b.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a separate program (for each time domain) to set a interval timer in 10sec and
                10micro second
              b. ITIMER_VIRTUAL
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
    printf("Hello Abhi! - Virtual timer expired! Signal received: %d\n", signum);
}

int main() {
    struct itimerval timer;

    // Attach handler for SIGVTALRM
    signal(SIGVTALRM, handler);

    // Set timer: first expiry after 10 microsec, repeat every 10 microsec
    timer.it_value.tv_sec = 0;
    timer.it_value.tv_usec = 10;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 10;

    // Start timer
    setitimer(ITIMER_VIRTUAL, &timer, NULL);

    // Busy loop (must consume CPU, sleep won't trigger this!)
    while (1) {
        int x = 0;
        for (int i = 0; i < 100000; i++) x += i; // CPU work
    }

    return 0;
}


/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q1$ gcc q1b.c -o q1b.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q1$ ./q1b.out
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
Hello Abhi! - Virtual timer expired! Signal received: 26
============================================================================
*/