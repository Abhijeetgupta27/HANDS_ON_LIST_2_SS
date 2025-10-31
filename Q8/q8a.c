/*
============================================================================
Name : 8a.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a separate program using signal system call to catch the following signals.
                a. SIGSEGV
Date: 26th September 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

void handler(int sig) {
    printf("Caught signal SIGSEGV (Segmentation Fault)\n");
    exit(1);
}

int main() {
    signal(SIGSEGV, handler);

    int *ptr = NULL;   // NULL pointer
    *ptr = 10;         // Will cause segmentation fault

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ g++ q8a.c -o q8a.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ ./q8a.out
Caught signal SIGSEGV (Segmentation Fault)

============================================================================
*/