#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>
#define PORT 8080
#define BUFFER_SIZE 1024
#define WINDOW_SIZE 4
#define TOTAL_PACKETS 5
#define TIMEOUT 3  // seconds
int main() {
	int sockfd;
	struct sockaddr_in serv_addr;
	socklen_t addr_len = sizeof(serv_addr);
	char buffer[BUFFER_SIZE];
	int base = 1, next_to_send = 1;
	int acked[TOTAL_PACKETS+1];
	time_t timer[TOTAL_PACKETS+1];
	memset(acked, 0, sizeof(acked));
	sockfd = socket(AF_INET, SOCK_DGRAM, 0);
	if (sockfd < 0) { 
		perror("Socket creation failed"); 
		exit(EXIT_FAILURE); 
	}
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_port = htons(PORT);
	inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);
	struct timeval tv;
	tv.tv_sec = 1; tv.tv_usec = 0;
	setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
	printf("Client: Sending packets...\n");
	while (base <= TOTAL_PACKETS) {
		// Send all packets in window
	   while (next_to_send < base + WINDOW_SIZE && next_to_send <= TOTAL_PACKETS) {
		sprintf(buffer, "%d", next_to_send);
		sendto(sockfd, buffer, strlen(buffer)+1, 0, (struct sockaddr*)&serv_addr, addr_len);
		printf("Client: Packet %d sent\n", next_to_send);
		timer[next_to_send] = time(NULL);
		next_to_send++;
	}
 	// Receive ACK   
    	memset(buffer, 0, BUFFER_SIZE);   
    	int n = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, NULL, NULL);   
    	if (n > 0) {   
        	int ack = atoi(buffer);   
        	if (!acked[ack]) {   
            		printf("Client: ACK received for %d\n", ack);   
            		acked[ack] = 1;   
        	}   
    	}	   
 	// Check timeout for each packet in window   
    	time_t now = time(NULL);   
    	for (int i = base; i < next_to_send; i++) {   
        	if (!acked[i] && difftime(now, timer[i]) >= TIMEOUT) {   
            		sprintf(buffer, "%d", i);   
            		sendto(sockfd, buffer, strlen(buffer)+1, 0, (struct sockaddr*)&serv_addr, addr_len);   
            		timer[i] = time(NULL);   
            		printf("Client: Timeout! Retransmitted packet %d\n", i);   
        	}   
    	}   
 	 // Slide window   
    	while (acked[base] && base <= TOTAL_PACKETS) base++;   
	}   
	printf("Client: All packets sent successfully.\n");   
	close(sockfd);   
	return 0;
}
