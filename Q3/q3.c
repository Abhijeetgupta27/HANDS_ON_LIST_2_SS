/*
============================================================================
Name : 3.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a program to print the system resource limits. Use getrlimit system call.
Date: 23rd September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <unistd.h>

int main() {
    struct rlimit rl;

    // 1. First, get current limits
    if (getrlimit(RLIMIT_NOFILE, &rl) == 0) {
        printf("Before change: soft = %ld, hard = %ld\n", rl.rlim_cur, rl.rlim_max);
    }

    // 2. Set new limits
    rl.rlim_cur = 2048;  // new soft limit
    // rl.rlim_max = 4096; // hard limit can also be changed if needed and user is root

    if (setrlimit(RLIMIT_NOFILE, &rl) != 0) {
        perror("setrlimit failed");
        exit(1);
    }

    // 3. Verify new limits
    if (getrlimit(RLIMIT_NOFILE, &rl) == 0) {
        printf("After change: soft = %ld, hard = %ld\n", rl.rlim_cur, rl.rlim_max);
    }

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q3$ gcc q3.c -o q3.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q3$ ./q3.out
Before change: soft = 1073741816, hard = 1073741816
After change: soft = 2048, hard = 1073741816
============================================================================
*/