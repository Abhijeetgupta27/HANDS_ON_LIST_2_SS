/*
============================================================================
Name : 2.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a program to print the system resource limits. Use getrlimit system call.
Date: 23rd September 2025
============================================================================
*/

#include <stdio.h>
#include <sys/resource.h>
#include <unistd.h>

int main() {
    struct rlimit rl;

    // 1. Maximum CPU time in seconds
    if (getrlimit(RLIMIT_CPU, &rl) == 0) {
        printf("CPU time limit: soft = %ld sec, hard = %ld sec\n", rl.rlim_cur, rl.rlim_max);
    }

    // 2. Maximum file size in bytes
    if (getrlimit(RLIMIT_FSIZE, &rl) == 0) {
        printf("File size limit: soft = %ld bytes, hard = %ld bytes\n", rl.rlim_cur, rl.rlim_max);
    }

    // 3. Maximum number of open files
    if (getrlimit(RLIMIT_NOFILE, &rl) == 0) {
        printf("Max open files: soft = %ld, hard = %ld\n", rl.rlim_cur, rl.rlim_max);
    }

    // 4. Maximum stack size
    if (getrlimit(RLIMIT_STACK, &rl) == 0) {
        printf("Stack size limit: soft = %ld bytes, hard = %ld bytes\n", rl.rlim_cur, rl.rlim_max);
    }

    return 0;
}


/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q2$ gcc q2.c -o q2.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q2$ ./q2.out
CPU time limit: soft = -1 sec, hard = -1 sec
File size limit: soft = -1 bytes, hard = -1 bytes
Max open files: soft = 1073741816, hard = 1073741816
Stack size limit: soft = 8388608 bytes, hard = -1 bytes
============================================================================
*/