#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_OPTIONS 5
#define BUFFER_SIZE 1024
#define OPTION_SIZE 128

typedef struct
{
    char options[MAX_OPTIONS][OPTION_SIZE];
    int votes[MAX_OPTIONS];
    int count;
    pthread_mutex_t lock;
}Poll;

Poll poll;

void* handle_client(void* arg)
{
    int client_fd = *(int*)arg;
    free(arg);

    char buffer[BUFFER_SIZE];
    
    memset(buffer, 0, BUFFER_SIZE);
    snprintf(buffer, BUFFER_SIZE, "Welcome to the Polling Server!\nPoll Options:\n");
    for (int i = 0; i < poll.count; i++) 
    {
        char temp[BUFFER_SIZE];
        snprintf(temp, BUFFER_SIZE, "%d. %s\n", i + 1, poll.options[i]);
        strncat(buffer, temp, BUFFER_SIZE - strlen(buffer) - 1);
    }
    send(client_fd, buffer, strlen(buffer), 0);

    memset(buffer, 0, BUFFER_SIZE);
    int received = recv(client_fd, buffer, BUFFER_SIZE, 0);
    if (received <= 0) 
    {
        close(client_fd);
        return NULL;
    }

    int choice = atoi(buffer);
    if (choice < 1 || choice > poll.count)
    {
        snprintf(buffer, BUFFER_SIZE, "Invalid choice. Please try again.\n");
        send(client_fd, buffer, strlen(buffer), 0);
        close(client_fd);
        return NULL;
    }

    pthread_mutex_lock(&poll.lock);
    poll.votes[choice - 1]++;
    printf("Current Votes:\n");
    for (int i = 0; i < poll.count; i++)
    {
        printf("%s: %d\n", poll.options[i], poll.votes[i]);
    }
    fflush(stdout);
    pthread_mutex_unlock(&poll.lock);
    
    snprintf(buffer, BUFFER_SIZE, "Thank you for voting for %s!\n", poll.options[choice - 1]);
    send(client_fd, buffer, strlen(buffer), 0);

    close(client_fd);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        return 1;
    }

    poll.count = 2;
    strcpy(poll.options[0], "Arsenal");
    strcpy(poll.options[1], "PSG");
    memset(poll.votes, 0, sizeof(poll.votes));
    pthread_mutex_init(&poll.lock, NULL);

    int PORT = atoi(argv[1]);
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        fprintf(stderr, "Failed to bind socket\n");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if (listen(fd, 10) == -1) {
        fprintf(stderr, "Failed to listen on socket\n");
        close(fd);
        exit(EXIT_FAILURE);
    }
    printf("Ready To Get Votes on port %d...\n", PORT);

    while (1)
    {
        int client_fd = accept(fd, NULL, NULL);
        if (client_fd == -1) { perror("accept"); continue; }

        int* arg = malloc(sizeof(int));
        *arg = client_fd;
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, arg);
        pthread_detach(thread_id);
    }

    close(fd);
    pthread_mutex_destroy(&poll.lock);

    return 0;
}
