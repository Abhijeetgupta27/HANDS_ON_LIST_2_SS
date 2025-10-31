/*
============================================================================
Name : 34a.c
Author : ABHIJEET KUMAR GUPTA
Description :Write a program to create a concurrent server.
              a. use fork
              b. use pthread_create
Date: 30th September 2025
============================================================================
*/  

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 8080

void handle_client(int client_socket) {
    char buffer[1024];
    read(client_socket, buffer, sizeof(buffer));
    printf("Client: %s\n", buffer);

    const char *msg = "Hello from Fork Server";
    write(client_socket, msg, strlen(msg));
    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) { perror("socket"); exit(EXIT_FAILURE); }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind"); exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(server_fd, 5) < 0) { perror("listen"); exit(EXIT_FAILURE); }
    printf("Fork-based concurrent server listening on port %d\n", PORT);

    while (1) {
        client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (client_socket < 0) { perror("accept"); continue; }

        // Fork a new process for the client
        if (fork() == 0) {
            close(server_fd);  // child doesn't need the listening socket
            handle_client(client_socket);
            exit(0);
        } else {
            close(client_socket); // parent closes connected socket
            waitpid(-1, NULL, WNOHANG); // reap zombie children
        }
    }

    return 0;
}

/*
============================================================================
OUTPUT:

On Terminal-1

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q34$ gcc q34a.c -o q34a.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q34$ ./q34a.out
Fork-based concurrent server listening on port 8080
Client: Hello Server

On Terminal-2

abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q34$ gcc q34_client.c -o q34c.out
abhijeet@abhijeet-Inspiron-3501:~/Desktop/Semester-1/System Software/HOL-2/Q34$ ./q34c.out
Server replied: Hello from Fork Server

============================================================================
*/