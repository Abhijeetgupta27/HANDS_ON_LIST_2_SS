/*
============================================================================
Name : 13a.c
Author : ABHIJEET KUMAR GUPTA
Description : Write two programs: first program is waiting to catch SIGSTOP 
              signal, the second program will send the signal 
              (using kill system call). Find out whether the first program 
              is able to catch the signal or not.
Date: 27th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    FILE *fp;

    printf("Cannot catch SIGSTOP signal\n");
    printf("Process PID = %d\n", getpid());

    // Write PID into pid.txt
    fp = fopen("pid.txt", "w");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }
    fprintf(fp, "%d", getpid());
    fclose(fp);

    printf("PID written to pid.txt. Waiting for SIGSTOP signal...\n");

    while (1) {
        sleep(1);
    }

    return 0;
}



/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q13$ g++ q13a.c -o q13a.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q13$ ./q13a.out
Cannot catch SIGSTOP signal
Process PID = 21826
PID written to pid.txt. Waiting for SIGSTOP signal...

============================================================================
*/