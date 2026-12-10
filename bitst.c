#include <stdio.h>

int main()
{
    char data[100], result[200];
    int i, j = 0, count = 0;

    printf("Enter binary data: ");
    scanf("%99s", data);

    for(i = 0; data[i] != '\0'; i++)
    {
        result[j++] = data[i];

        if(data[i] == '1')
        {
            count++;

            if(count == 5)
            {
                result[j++] = '0';
                count = 0;
            }
        }
        else
        {
            count = 0;
        }
    }

    result[j] = '\0';

    printf("Stuffed data: %s\n", result);

    return 0;
}
