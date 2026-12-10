
#include <stdio.h>
#include <stdint.h>

void printIP(uint64_t ip) {
    printf("%llu.%llu.%llu.%llu",
        (ip >> 24) & 255,
        (ip >> 16) & 255,
        (ip >> 8) & 255,
        ip & 255);
}

int main() {
    unsigned int a, b, c, d;
    int prefix, n;
    unsigned long long hosts[50];

    printf("Enter network (example 172.16.0.0/16): ");
    scanf("%u.%u.%u.%u/%d", &a, &b, &c, &d, &prefix);

    if (prefix < 0 || prefix > 30) {
        printf("Invalid prefix\n");
        return 0;
    }

    printf("Enter number of subnets (max 50): ");
    scanf("%d", &n);

    if (n < 1 || n > 50) {
        printf("Invalid number of subnets\n");
        return 0;
    }

    printf("Enter required hosts for each subnet:\n");

    for (int i = 0; i < n; i++)
        scanf("%llu", &hosts[i]);

    // Sort host requirements in descending order
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (hosts[i] < hosts[j]) {
                unsigned long long temp = hosts[i];
                hosts[i] = hosts[j];
                hosts[j] = temp;
            }
        }
    }

    uint64_t ip = ((uint64_t)a << 24) |
                  ((uint64_t)b << 16) |
                  ((uint64_t)c << 8) | d;

    uint64_t mask = prefix == 0 ? 0 :
                    (0xFFFFFFFFULL << (32 - prefix)) & 0xFFFFFFFFULL;

    uint64_t base = ip & mask;
    uint64_t capacity = 1ULL << (32 - prefix);
    uint64_t next = base;

    for (int i = 0; i < n; i++) {
        int hostBits = 2;
        uint64_t block = 4;

        while (block - 2 < hosts[i] && hostBits < 32) {
            hostBits++;
            block *= 2;
        }

        if (block - 2 < hosts[i]) {
            printf("Host requirement too large\n");
            return 0;
        }

        // Align the next subnet to its block size
        uint64_t network = ((next + block - 1) / block) * block;

        if (network + block > base + capacity) {
            printf("Network capacity exceeded!\n");
            return 0;
        }

        int newPrefix = 32 - hostBits;

        printf("\nSubnet %d", i + 1);
        printf("\nHosts required: %llu", hosts[i]);
        printf("\nPrefix: /%d", newPrefix);
        printf("\nTotal addresses: %llu", block);
        printf("\nUsable hosts: %llu", block - 2);

        printf("\nNetwork:   ");
        printIP(network);

        printf("\nFirst IP:  ");
        printIP(network + 1);

        printf("\nLast IP:   ");
        printIP(network + block - 2);

        printf("\nBroadcast: ");
        printIP(network + block - 1);

        printf("\n");

        next = network + block;
    }

    return 0;
}
