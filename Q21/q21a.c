/*
============================================================================
Name : 21a.c
Author : ABHIJEET KUMAR GUPTA
Description :Write two programs so that both can communicate by FIFO.
              -Use two way communication.
Date: 30th September 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

#define FIFO1 "fifo1"   // For Process1 -> Process2
#define FIFO2 "fifo2"   // For Process2 -> Process1

int main() {
    char buf[100];
    int fd1, fd2;

    // Create the FIFOs if they don't exist
    mkfifo(FIFO1, 0666);
    mkfifo(FIFO2, 0666);

    while (1) {
        // Write message to Process2
        fd1 = open(FIFO1, O_WRONLY);
        printf("Process1: Enter message: ");
        fgets(buf, sizeof(buf), stdin);
        write(fd1, buf, strlen(buf)+1);
        close(fd1);

        // Exit condition
        if (strncmp(buf, "exit", 4) == 0) {
            break;
        }

        // Read reply from Process2
        fd2 = open(FIFO2, O_RDONLY);
        read(fd2, buf, sizeof(buf));
        printf("Process1 received: %s\n", buf);
        close(fd2);
    }
    return 0;
}

/*
============================================================================
OUTPUT:

On Terminal-1

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q21$ gcc q21a.c -o q21a.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q21$ gcc q21b.c -o q21b.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q21$ ./q21a.out
Process1: Enter message: Hello Abhi!
Process1 received: Hello!!

Process1: Enter message: exit

On Terminal-2

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q21$ gcc q21a.c -o q21a.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q21$ gcc q21b.c -o q21b.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q21$ ./q21b.out
Process2 received: Hello Abhi!

Process2: Enter reply: Hello!!
Process2 received: exit

============================================================================
*/