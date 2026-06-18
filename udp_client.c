#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdlib.h>

#define PORT 5000
#define MAXLINE 1000

int main() {
    char buffer[MAXLINE];
    char message[MAXLINE];
    int sockfd;
    struct sockaddr_in servaddr;

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    // Using connect() on UDP is optional but allows us to use send/recv 
    // instead of sendto/recvfrom. I'll keep your structure for consistency.

    printf("Chat started. Type 'exit' to quit.\n");

    while (1) {
        printf("client: ");
        fgets(message, MAXLINE, stdin);

        // Send message
        sendto(sockfd, message, strlen(message), 0, (struct sockaddr*)&servaddr, sizeof(servaddr));

        if (strncmp(message, "exit", 4) == 0) break;

        // Receive response
        int n = recvfrom(sockfd, buffer, MAXLINE, 0, NULL, NULL);
        buffer[n] = '\0';

        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Server closed the connection.\n");
            break;
        }

        printf("Server: %s", buffer);
    }

    close(sockfd);
    return 0;
}
