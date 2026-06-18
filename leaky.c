#include <stdio.h>
#include <stdlib.h>

void leaky_bucket(int bucket_capacity, int leak_rate, int num_packets, int packets[]) {
    int bucket = 0; // Current bucket level

    printf("Time\tIncoming\tBucket\tLeaked\tRemaining\tStatus\n");
    for (int i = 0; i < num_packets; i++) {
        int status = 0; // 0 = Normal, 1 = Overflow, 2 = Underflow
        printf("%d%10d", i + 1, packets[i]);

        // Add incoming packets to the bucket
        bucket += packets[i];
        if (bucket > bucket_capacity) {
            status = 1; // Overflow
            printf("%10d", bucket_capacity);
            bucket = bucket_capacity; // Discard excess packets
        } else {
            printf("%10d", bucket);
        }

        // Leak out packets at the constant rate
        int leaked = (bucket >= leak_rate) ? leak_rate : bucket;
        if (leaked < leak_rate) {
            status = 2; // Underflow
        }
        bucket -= leaked;

        // Print leaked, remaining, and status
        printf("%10d%10d\t", leaked, bucket);
        if (status == 1)
            printf("Overflow\n");
        else if (status == 2)
            printf("Underflow\n");
        else
            printf("Normal\n");
    }

    // Empty the bucket after all packets are processed
    int time = num_packets + 1;
    while (bucket > 0) {
        int leaked = (bucket >= leak_rate) ? leak_rate : bucket;
        int status = (leaked < leak_rate) ? 2 : 0; // Underflow if less than leak_rate

        printf("%d%10d%10d%10d%10d\t", time, 0, bucket, leaked, bucket - leaked);
        if (status == 2)
            printf("Underflow\n");
        else
            printf("Normal\n");

        bucket -= leaked;
        time++;
    }
}

int main() {
    int bucket_capacity, leak_rate, num_packets;

    printf("Enter the bucket capacity: ");
    scanf("%d", &bucket_capacity);

    printf("Enter the leak rate: ");
    scanf("%d", &leak_rate);

    printf("Enter the number of packets: ");
    scanf("%d", &num_packets);

    int packets[num_packets];
    printf("Enter the size of each incoming packet:\n");
    for (int i = 0; i < num_packets; i++) {
        scanf("%d", &packets[i]);
    }

    printf("\nLeaky Bucket Simulation:\n");
    leaky_bucket(bucket_capacity, leak_rate, num_packets, packets);

    return 0;
}
