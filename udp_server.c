#include <stdio.h>
#include <strings.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>

#define PORT 5000
#define MAXLINE 1000

int main() {
    char buffer[MAXLINE];
    char reply[MAXLINE];
    int listenfd, len;
    struct sockaddr_in servaddr, cliaddr;

    bzero(&servaddr, sizeof(servaddr));
    bzero(&cliaddr, sizeof(cliaddr));

    listenfd = socket(AF_INET, SOCK_DGRAM, 0);

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    bind(listenfd, (struct sockaddr*)&servaddr, sizeof(servaddr));

    printf("Server listening on port %d...\n", PORT);
    len = sizeof(cliaddr);

    while (1) {
        // Clear buffer and receive
        int n = recvfrom(listenfd, buffer, MAXLINE, 0, (struct sockaddr*)&cliaddr, &len);
        buffer[n] = '\0';

        // Check for exit condition
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Client has exited the chat.\n");
            break;
        }

        printf("Client: %s", buffer);

        // Take reply input
        printf("Enter reply (or 'exit' to quit): ");
        fgets(reply, MAXLINE, stdin);

        // Send reply
        sendto(listenfd, reply, strlen(reply), 0, (struct sockaddr*)&cliaddr, len);

        if (strncmp(reply, "exit", 4) == 0) break;
    }

    close(listenfd);
    return 0;
}
