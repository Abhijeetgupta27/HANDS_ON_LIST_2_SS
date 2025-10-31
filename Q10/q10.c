/*
============================================================================
Name : 10.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a separate program using sigaction system call to catch the following signals.
               a. SIGSEGV
Date: 26th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

void handler(int sig) {
    printf("Caught SIGSEGV (Segmentation Fault)\n");
    exit(1);
}

int main() {
    struct sigaction act;
    act.sa_handler = handler;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    sigaction(SIGSEGV, &act, NULL);

    int *ptr = NULL;
    *ptr = 42;   // Force segmentation fault

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q10$ g++ q10.c -o q10.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q10$ ./q10.out
Caught SIGSEGV (Segmentation Fault)

============================================================================
*/