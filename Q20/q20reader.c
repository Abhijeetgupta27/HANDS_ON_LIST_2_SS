/*
============================================================================
Name : 20reader.c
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
int main() {
    int fd;
    char buf[100];

    // Open FIFO for reading
    fd = open("myfifo", O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    // Read message from FIFO
    read(fd, buf, sizeof(buf));
    printf("Reader: Received message: %s\n", buf);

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