#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) 
{
    if (argc != 2) 
    { 
        fprintf(stderr, "Usage: %s <port>\n", argv[0]); 
        return 1; 
    }

    int PORT = atoi(argv[1]);

    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    int received = recv(fd, buffer, BUFFER_SIZE - 1, 0);
    if (received <= 0)
    {
        close(fd);
        fprintf(stderr, "Failed to receive data from server\n");
        exit(EXIT_FAILURE);
    }
    
    buffer[received] = '\0';
    printf("%s", buffer);

    printf("Enter your choice: ");
    memset(buffer, 0, BUFFER_SIZE);
    fgets(buffer, BUFFER_SIZE, stdin);
    send(fd, buffer, strlen(buffer), 0);

    memset(buffer, 0, BUFFER_SIZE);
    received = recv(fd, buffer, BUFFER_SIZE - 1, 0);
    if (received > 0)
    {
        buffer[received] = '\0';
        printf("%s", buffer);
    }
    else
    {
        fprintf(stderr, "Failed to receive response from server\n");
    }
    close(fd);

    return 0;
}
