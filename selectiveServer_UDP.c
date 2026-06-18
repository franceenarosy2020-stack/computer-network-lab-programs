#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>
#define PORT 8080
#define BUFFER_SIZE 1024
#define LOSS_PROBABILITY 30  // % chance of ACK loss
#define TOTAL_PACKETS 5
int main() {
	int sockfd;
	struct sockaddr_in serv_addr, cli_addr;
	socklen_t addr_len = sizeof(cli_addr);
	char buffer[BUFFER_SIZE];
	int ack;
	srand(time(0));
	sockfd = socket(AF_INET, SOCK_DGRAM, 0);
	if (sockfd < 0) {
		perror("Socket creation failed");
		exit(EXIT_FAILURE);
	}
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_addr.s_addr = INADDR_ANY;
	serv_addr.sin_port = htons(PORT);
	if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {   
    		perror("Bind failed");   
    		exit(EXIT_FAILURE);   
	}   
 	int received[TOTAL_PACKETS + 1]; //Array to track which packets are received  
	memset(received, 0, sizeof(received));   
	printf("Server: Waiting for packets...\n");   
	while (1) {   
    		memset(buffer, 0, BUFFER_SIZE);   
    		int n = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr*)&cli_addr,&addr_len);
		if (n <= 0) continue;//If no data received → ignore and continue loop
		ack = atoi(buffer);//Converts received string to integer packet number
		if (ack < 1 || ack > TOTAL_PACKETS) continue;//Ignore packet if number is invalid
		printf("Server: Received packet %d\n", ack);
		// Simulate random ACK loss
		if (rand() % 100 < LOSS_PROBABILITY) {
			printf("Server: ACK for %d lost!\n\n", ack);
			continue;
		}
		received[ack] = 1;
		sprintf(buffer, "%d", ack);
		sendto(sockfd, buffer, strlen(buffer)+1, 0, (struct sockaddr*)&cli_addr, addr_len);
		printf("Server: ACK sent for %d\n\n", ack);
		// Check if all packets received
		int all_received = 1;//Assume all packets received
		for (int i = 1; i <= TOTAL_PACKETS; i++) {
			if (!received[i]) { all_received = 0; break; }//if any packet missing → set flag to 0
		}
		if (all_received) break;//If all packets arrived → exit loop
	}
	printf("Server: All packets received.\n");
	close(sockfd);
	return 0;
}
