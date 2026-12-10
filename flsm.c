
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

    printf("Enter network (example 10.0.0.0/8): ");
    scanf("%u.%u.%u.%u/%d", &a, &b, &c, &d, &prefix);

    printf("Enter number of subnets: ");
    scanf("%d", &n);

    uint64_t ip = ((uint64_t)a << 24) |
                  ((uint64_t)b << 16) |
                  ((uint64_t)c << 8) | d;

    uint64_t mask = prefix == 0 ? 0 :
                    (0xFFFFFFFFULL << (32 - prefix)) & 0xFFFFFFFFULL;

    uint64_t base = ip & mask;
    int borrowed = 0;
    uint64_t count = 1;

    while (count < n) {
        borrowed++;
        count *= 2;
    }

    int newPrefix = prefix + borrowed;

    if (prefix < 0 || prefix > 30 || newPrefix > 30 ||
        n < 1 || count > n * 1ULL * 2) {
        printf("Invalid network or subnet count\n");
        return 0;
    }

    uint64_t block = 1ULL << (32 - newPrefix);

    if (count * block > (1ULL << (32 - prefix))) {
        printf("Not enough addresses in the network\n");
        return 0;
    }

    printf("\nNew prefix: /%d\n", newPrefix);
    printf("Usable hosts per subnet: %llu\n", block - 2);

    for (int i = 0; i < n; i++) {
        uint64_t network = base + i * block;

        printf("\nSubnet %d\n", i + 1);

        printf("Network:   ");
        printIP(network);

        printf("\nFirst IP:  ");
        printIP(network + 1);

        printf("\nLast IP:   ");
        printIP(network + block - 2);

        printf("\nBroadcast: ");
        printIP(network + block - 1);

        printf("\nPrefix: /%d\n", newPrefix);
    }

    return 0;
}
