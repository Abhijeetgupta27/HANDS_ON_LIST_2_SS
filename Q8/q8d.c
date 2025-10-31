/*
============================================================================
Name : 8d.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a separate program using signal system call to catch the following signals.
                d. SIGALRM (use alarm system call)
Date: 26th September 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal SIGALRM (after 5 seconds)\n");
}

int main() {
    signal(SIGALRM, handler);

    alarm(5);   // Send SIGALRM after 5 seconds

    while (1) {
        printf("Hello Abhi!...\n");
        sleep(1);
    }

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ g++ q8d.c -o q8d.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q8$ ./q8d.out
Hello Abhi!...
Hello Abhi!...
Hello Abhi!...
Hello Abhi!...
Hello Abhi!...
Caught signal SIGALRM (after 5 seconds)

============================================================================
*/
