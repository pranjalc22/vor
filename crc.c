
#include <stdio.h>
#include <string.h>

int main()
{
    char data[50], gen[20], temp[50];
    int i, j, n, m;

    printf("Enter 16-bit data: ");
    scanf("%16s", data);

    printf("Enter generator: ");
    scanf("%19s", gen);

    n = strlen(data);
    m = strlen(gen);

    strcpy(temp, data);

    for(i = 0; i < m - 1; i++)
        temp[n + i] = '0';

    temp[n + m - 1] = '\0';

    for(i = 0; i < n; i++)
    {
        if(temp[i] == '1')
        {
            for(j = 0; j < m; j++)
            {
                if(temp[i + j] == gen[j])
                    temp[i + j] = '0';
                else
                    temp[i + j] = '1';
            }
        }
    }

    printf("CRC remainder: ");

    for(i = n; i < n + m - 1; i++)
        printf("%c", temp[i]);

    printf("\n");

    return 0;
}
