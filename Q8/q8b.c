/*
============================================================================
Name : 8b.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a separate program using signal system call to catch the following signals.
                b. SIGINT
Date: 26th September 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

void handler(int sig) {
    printf("Caught signal SIGINT (Ctrl+C pressed) — Exiting now.\n");
    exit(0);   // terminate program
}

int main() {
    signal(SIGINT, handler);

    while (1) {
        printf("Running... Press Ctrl+C\n");
        sleep(2);
    }

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ g++ q8b.c -o q8b.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ ./q8b.out
Running... Press Ctrl+C
Running... Press Ctrl+C
^CCaught signal SIGINT (Ctrl+C pressed) — Exiting now.

============================================================================
*/
