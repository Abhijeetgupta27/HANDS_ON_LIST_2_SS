/*
============================================================================
Name : 7.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a simple program to print the created thread ids.
Date: 26th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Function that will be executed by each thread
void* thread_function(void* arg) {
    printf("Hello from Abhi! My Thread ID: %lu\n", pthread_self());
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;

    // Creating three threads
    if (pthread_create(&t1, NULL, thread_function, NULL) != 0) {
        perror("Failed to create thread 1");
        exit(1);
    }

    if (pthread_create(&t2, NULL, thread_function, NULL) != 0) {
        perror("Failed to create thread 2");
        exit(1);
    }

    if (pthread_create(&t3, NULL, thread_function, NULL) != 0) {
        perror("Failed to create thread 3");
        exit(1);
    }

    // Wait for threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("All threads finished execution.\n");

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q7$ g++ q7.c -o q7.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q7$ ./q7.out
Hello from Abhi! My Thread ID: 138925567899328
Hello from Abhi! My Thread ID: 138925559506624
Hello from Abhi! My Thread ID: 138925551113920
All threads finished execution.

============================================================================
*/