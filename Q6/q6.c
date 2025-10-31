/*
============================================================================
Name : 6.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a simple program to create three threads.
Date: 26th September 2025
============================================================================
*/


// Threads_example.c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Function executed by each thread
void* thread_function(void* arg) {
    int thread_id = *(int*)arg;   // thread number
    printf("Hello Abhi!! - Thread: %d (ID: %lu)\n", thread_id, pthread_self());
    return NULL;
}

int main() {
    pthread_t threads[3];   // array to hold thread IDs
    int thread_ids[3];      // to pass unique id to each thread

    // Create 3 threads
    for (int i = 0; i < 3; i++) {
        thread_ids[i] = i + 1; // thread numbers: 1,2,3
        if (pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]) != 0) {
            perror("pthread_create failed");
            exit(1);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished execution\n");
    return 0;
}



/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q6$ g++ q6.c -o q6.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q6$ ./q6.out
Hello Abhi!! - Thread: 1 (ID: 127835173811904)
Hello Abhi!! - Thread: 2 (ID: 127835165419200)
Hello Abhi!! - Thread: 3 (ID: 127835157026496)
All threads finished execution

============================================================================
*/