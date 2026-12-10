
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int n, channels, i, freq;

    printf("Enter number of bits: ");
    scanf("%d", &n);

    printf("Enter number of channels: ");
    scanf("%d", &channels);

    srand(time(0));

    printf("\nBit\tTransmitter\tReceiver\n");

    for(i = 1; i <= n; i++)
    {
        freq = rand() % channels + 1;

        printf("%d\t%d\t\t%d\n", i, freq, freq);
    }

    return 0;
}
