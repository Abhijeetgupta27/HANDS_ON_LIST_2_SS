/*
============================================================================
Name : 20writer.c
Author : ABHIJEET KUMAR GUPTA
Description :Write two programs so that both can communicate by FIFO.
              -Use one way communication.
Date: 30th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main() {
    int fd;
    char *msg = "Hello Abhijeet! This is data from writer.";

    // Open FIFO for writing
    fd = open("myfifo", O_WRONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    // Write message into FIFO
    write(fd, msg, strlen(msg)+1);
    printf("Writer: Message sent to FIFO\n");

    close(fd);
    return 0;
}

/*
============================================================================
OUTPUT:

On Terminal-1

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q20$ mkfifo myfifo
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q20$ gcc q20writer.c -o q20w.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q20$ gcc q20reader.c -o q20r.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q20$ ./q20r.out
Reader: Received message: Hello Abhijeet! This is data from writer.

On Terminal-2

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q20$ gcc q20reader.c -o q20r.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q20$ gcc q20writer.c -o q20w.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q20$ ./q20w.out 
Writer: Message sent to FIFO

============================================================================
*/