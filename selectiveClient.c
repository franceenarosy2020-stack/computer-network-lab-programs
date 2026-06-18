// selective_repeat_client.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define TIMEOUT 3
#define WINDOW_SIZE 3
#define TOTAL_PACKETS 4

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    struct timeval tv;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address");
        exit(EXIT_FAILURE);
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    printf("Client: Connected to server.\n");

    tv.tv_sec = TIMEOUT;
    tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof(tv));

    int base = 1;
    int acked[TOTAL_PACKETS + 1] = {0};
    int sent[TOTAL_PACKETS + 1] = {0};
    int total_acked = 0;
    int ack;

    while (total_acked < TOTAL_PACKETS) {

        // Send packets inside window
        for (int i = base; i < base + WINDOW_SIZE && i <= TOTAL_PACKETS; i++) {
            if (!sent[i]) {
                printf("Client: Sending packet %d\n", i);
                sprintf(buffer, "%d", i);
                send(sock, buffer, strlen(buffer)+1, 0);
                sent[i] = 1;
            }
        }

        // Wait for ACK
        memset(buffer, 0, BUFFER_SIZE);
        int valread = read(sock, buffer, BUFFER_SIZE);

        if (valread > 0) {
            ack = atoi(buffer);
            printf("Client: ACK received for packet %d\n", ack);

            if (!acked[ack]) {
                acked[ack] = 1;
                total_acked++;
            }

            // Slide window forward
            while (acked[base] && base <= TOTAL_PACKETS) {
                base++;
            }

        } else {
            // Timeout → retransmit only unacknowledged packets in window
            printf("Client: Timeout! Retransmitting unacknowledged packets...\n");

            for (int i = base; i < base + WINDOW_SIZE && i <= TOTAL_PACKETS; i++) {
                if (!acked[i]) {
                    printf("Client: Resending packet %d\n", i);
                    sprintf(buffer, "%d", i);
                    send(sock, buffer, strlen(buffer)+1, 0);
                }
            }
        }
    }

    printf("Client: All packets sent successfully.\n");
    close(sock);
    return 0;
}
