/*
============================================================================
Name : 8c.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a separate program using signal system call to catch the following signals.
                c. SIGFPE
Date: 26th September 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

void handler(int sig) {
    printf("Caught signal SIGFPE (Divide by zero)\n");
    exit(1);
}

int main() {
    signal(SIGFPE, handler);

    int a = 5, b = 0;
    int c = a / b;   // Divide by zero → SIGFPE

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ g++ q8c.c -o q8c.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ ./q8c.out
Caught signal SIGFPE (Divide by zero)

============================================================================
*/