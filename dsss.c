
#include <stdio.h>

int main()
{
    char data[100], pn[100];
    int i, j, bit, chip, spread, sum;

    printf("Enter binary data: ");
    scanf("%99s", data);

    printf("Enter PN sequence: ");
    scanf("%99s", pn);

    for(i = 0; data[i] != '\0'; i++)
    {
        bit = (data[i] == '1') ? 1 : -1;
        sum = 0;

        for(j = 0; pn[j] != '\0'; j++)
        {
            chip = (pn[j] == '1') ? 1 : -1;

            spread = bit * chip;

            printf("%d ", spread);

            sum += spread * chip;
        }

        printf(" Recovered bit: %d\n", (sum > 0) ? 1 : 0);
    }

    return 0;
}
