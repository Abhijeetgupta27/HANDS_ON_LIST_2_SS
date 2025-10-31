/*
============================================================================
Name : 5.c
Author : ABHIJEET KUMAR GUPTA
Description :
Write a program to print the system limitation of
 a. maximum length of the arguments to the exec family of functions.
 b. maximum number of simultaneous process per user id.
 c. number of clock ticks (jiffy) per second.
 d. maximum number of open files
 e. size of a page
 f. total number of pages in the physical memory
 g. number of currently available pages in the physical memory.

Date: 26th September 2025
============================================================================
*/

// system_limits.c
#include <stdio.h>
#include <unistd.h>

int main() {
    printf("a. Maximum length of arguments to exec: %ld\n", sysconf(_SC_ARG_MAX));
    printf("b. Maximum number of simultaneous processes per user ID: %ld\n", sysconf(_SC_CHILD_MAX));
    printf("c. Number of clock ticks (jiffy) per second: %ld\n", sysconf(_SC_CLK_TCK));
    printf("d. Maximum number of open files: %ld\n", sysconf(_SC_OPEN_MAX));
    printf("e. Size of a page: %ld bytes\n", sysconf(_SC_PAGESIZE));
    printf("f. Total number of pages in physical memory: %ld\n", sysconf(_SC_PHYS_PAGES));
    printf("g. Number of currently available pages in physical memory: %ld\n", sysconf(_SC_AVPHYS_PAGES));

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q5$ g++ q5.c -o q5.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q5$ ./q5.out
a. Maximum length of arguments to exec: 2097152
b. Maximum number of simultaneous processes per user ID: 27832
c. Number of clock ticks (jiffy) per second: 100
d. Maximum number of open files: 1073741816
e. Size of a page: 4096 bytes
f. Total number of pages in physical memory: 1830905
g. Number of currently available pages in physical memory: 253493

============================================================================
*/