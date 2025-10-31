/*
============================================================================
Name : 19.c
Author : ABHIJEET KUMAR GUPTA
Description :Create a FIFO file by
a. mknod command
b. mkfifo command
c. use strace command to find out, which command (mknod or mkfifo) is better.
c. mknod system call
d. mkfifo library function
Date: 30th September 2025
============================================================================
*/

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    // Create FIFO using mknod system call
    if (mknod("myFifo", S_IFIFO | 0666, 0) == -1) {
        perror("mknod");
    } else {
        printf("FIFO 'myFifo' created using mknod()\n");
    }

    // Create FIFO using mkfifo library function
    if (mkfifo("myFifo1", 0666) == -1) {
        perror("mkfifo");
    } else {
        printf("FIFO 'myFifo1' created using mkfifo()\n");
    }

    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q19$ gcc q19.c -o q19.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q19$ ./q19.out
FIFO 'myFifo' created using mknod()
FIFO 'myFifo1' created using mkfifo()
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q19$ ls -l myFifo myFifo1
prw-rw-r-- 1 abhijeet abhijeet 0 Oct  1 16:44 myFifo
prw-rw-r-- 1 abhijeet abhijeet 0 Oct  1 16:44 myFifo1

============================================================================
*/