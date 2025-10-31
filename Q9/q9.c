/*
============================================================================
Name : 9.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a program to ignore a SIGINT signal then reset the default action of the SIGINT
              signal - Use signal system call.
Date: 26th September 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    // Step 1: Ignore SIGINT
    signal(SIGINT, SIG_IGN);
    printf("SIGINT is now ignored. Try pressing Ctrl+C...\n");
    sleep(5);  // Give time to test ignoring

    // Step 2: Reset SIGINT to default
    signal(SIGINT, SIG_DFL);
    printf("SIGINT is now reset to default. Press Ctrl+C again to terminate.\n");

    // Keep running so user can test again
    while (1) {
        printf("Running... Press Ctrl+C to test.\n");
        sleep(2);
    }

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q9$ g++ q9.c -o q9.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q9$ ./q9.out
SIGINT is now ignored. Try pressing Ctrl+C...
SIGINT is now reset to default. Press Ctrl+C again to terminate.
Running... Press Ctrl+C to test.
Running... Press Ctrl+C to test.
Running... Press Ctrl+C to test.
Running... Press Ctrl+C to test.
^C

============================================================================
*/