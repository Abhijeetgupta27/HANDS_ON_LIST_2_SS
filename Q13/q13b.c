/*
============================================================================
Name : 13b.c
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
#include <signal.h>

int main() {
    FILE *fp;
    pid_t pid;

    // Read PID from pid.txt
    fp = fopen("pid.txt", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }
    fscanf(fp, "%d", &pid);
    fclose(fp);

    printf("Read PID = %d from pid.txt\n", pid);

    // Send SIGSTOP
    if (kill(pid, SIGSTOP) == 0) {
        printf("Sent SIGSTOP to process %d\n", pid);
    } else {
        perror("kill");
    }

    return 0;
}


/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q13$ g++ q13a.c -o q13a.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q13$ g++ q13b.c -o q13b.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q13$ ./q13a.out &
[4] 22006
Cannot catch SIGSTOP signal
Process PID = 22006
PID written to pid.txt. Waiting for SIGSTOP signal...
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q13$ ./q13b.out
Read PID = 22006 from pid.txt
Sent SIGSTOP to process 22006

//(Program 1 is now paused (stopped).
Resume it with:)
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q13$ kill -SIGCONT 22006


============================================================================
*/