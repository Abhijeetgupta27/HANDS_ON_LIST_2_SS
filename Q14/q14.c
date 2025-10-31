/*
============================================================================
Name : 14.c
Author : ABHIJEET KUMAR GUPTA
Description : Write a simple program to create a pipe, write to the pipe,
              read from pipe and display on the monitor.
Date: 27th September 2025
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd[2];          // fd[0] for reading, fd[1] for writing
    char write_msg[] = "Hello Abhi!";
    char read_msg[100];

    // Step 1: Create the pipe
    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    // Step 2: Write to the pipe
    write(fd[1], write_msg, strlen(write_msg)+1); // +1 to include null terminator

    // Step 3: Read from the pipe
    read(fd[0], read_msg, sizeof(read_msg));

    // Step 4: Display the message
    printf("Message read from pipe: %s\n", read_msg);

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q14$ g++ q14.c -o q14.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q14$ ./q14.out
Message read from pipe: Hello Abhi!

============================================================================
*/