/*
============================================================================
Name : 4.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a program to measure how much time is taken to execute 100 getppid ( )
system call. Use time stamp counter.
Date: 26th September 2025
============================================================================
*/

// measure_getppid.c
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

// Function to read Time Stamp Counter
unsigned long long rdtsc() {
    unsigned int lo, hi;
    __asm__ __volatile__ ("rdtsc" : "=a"(lo), "=d"(hi));
    return ((unsigned long long)hi << 32) | lo;
}

int main() {
    unsigned long long start, end;
    int i;

    // Start reading timestamp
    start = rdtsc();

    // Call getppid() 100 times
    for (i = 0; i < 100; i++) {
        getppid();
    }

    // End reading timestamp
    end = rdtsc();

    printf("Total cycles for 100 getppid() calls: %llu\n", (end - start));
    printf("Average cycles per call: %llu\n", (end - start) / 100);

    return 0;
}


/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q4$ g++ q4.c -o q4.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q4$ ./q4.out
Total cycles for 100 getppid() calls: 92383
Average cycles per call: 923

============================================================================
*/