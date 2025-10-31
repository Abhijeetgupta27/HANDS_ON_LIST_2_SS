/*
============================================================================
Name : 34_client.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to create a concurrent server.
              a. use fork
              b. use pthread_create
Date: 30th September 2025
============================================================================
*/  

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *msg = "Hello Server";
    char buffer[1024] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { perror("socket"); exit(EXIT_FAILURE); }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Replace with server IP if running on different machine
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("Invalid address\n"); return -1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect"); return -1;
    }

    write(sock, msg, strlen(msg));
    read(sock, buffer, sizeof(buffer));

    printf("Server replied: %s\n", buffer);

    close(sock);
    return 0;
}

/*
============================================================================
OUTPUT:

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q34$ gcc q34_client.c -o q34c.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q34$ ./q34c.out
Server replied: Hello from Fork Server
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q34$ gcc q34_client.c -o q34c.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q34$ ./q34c.out
Server replied: Hello from Thread Server
============================================================================
*/