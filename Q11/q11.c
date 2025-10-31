/*
============================================================================
Name : 11.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal -
use sigaction system call.
Date: 27th September 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    struct sigaction act;

    // Step 1: Ignore SIGINT
    act.sa_handler = SIG_IGN;       // ignore handler
    sigemptyset(&act.sa_mask);      // no extra signals blocked
    act.sa_flags = 0;
    sigaction(SIGINT, &act, NULL);

    printf("SIGINT is now ignored. Try pressing Ctrl+C (nothing will happen)...\n");
    sleep(5);   // give time to test ignoring

    // Step 2: Reset SIGINT to default
    act.sa_handler = SIG_DFL;       // default action
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;
    sigaction(SIGINT, &act, NULL);

    printf("SIGINT reset to default. Press Ctrl+C again to terminate.\n");

    // Keep running
    while (1) {
        printf("Running... Press Ctrl+C.\n");
        sleep(2);
    }

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q11$ g++ q11.c -o q11.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q11$ ./q11.out
SIGINT is now ignored. Try pressing Ctrl+C (nothing will happen)...
^CSIGINT reset to default. Press Ctrl+C again to terminate.
Running... Press Ctrl+C.
Running... Press Ctrl+C.
Running... Press Ctrl+C.
^C

============================================================================
*/