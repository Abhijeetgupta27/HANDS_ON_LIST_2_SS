/*
============================================================================
Name : 22.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to wait for data to be written into FIFO within
              10 seconds, use select system call with FIFO.
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>

int main() {
    const char *fifo_name = "myfifo";
    int fd;
    char buffer[100];
    fd_set readfds;
    struct timeval timeout;

    // Open FIFO for reading (blocking)
    fd = open(fifo_name, O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Initialize fd_set
    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    // Set timeout: 10 seconds
    timeout.tv_sec = 10;
    timeout.tv_usec = 0;

    printf("Waiting for data on FIFO for 10 seconds...\n");

    // Wait using select
    int ret = select(fd+1, &readfds, NULL, NULL, &timeout);

    if (ret == -1) {
        perror("select");
    } else if (ret == 0) {
        printf("Timeout: No data received in 10 seconds.\n");
    } else {
        if (FD_ISSET(fd, &readfds)) {
            int n = read(fd, buffer, sizeof(buffer));
            if (n > 0) {
                buffer[n] = '\0';
                printf("Data received from FIFO: %s\n", buffer);
            }
        }
    }

    close(fd);
    return 0;
}

/*
============================================================================
OUTPUT:

On Terminal-1

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q22$ mkfifo myfifo
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q22$ gcc q22.c -o q22.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q22$ ./q22.out
Waiting for data on FIFO for 10 seconds...
Data received from FIFO: Hello Abhijeet

On Terminal-2

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q22$ echo "Hello Abhijeet" > myfifo

============================================================================
*/