
#include <stdio.h>

int main()
{
    int data[16], code[22];
    int i, j, k, p, count;

    printf("Enter 16 bits: ");
    for(i = 0; i < 16; i++)
        scanf("%1d", &data[i]);

    j = 0;

    for(i = 1; i <= 21; i++)
    {
        if(i == 1 || i == 2 || i == 4 || i == 8 || i == 16)
            code[i] = 0;
        else
            code[i] = data[j++];
    }

    for(p = 1; p <= 16; p = p * 2)
    {
        count = 0;

        for(i = 1; i <= 21; i++)
        {
            if((i & p) != 0 && i != p)
            {
                if(code[i] == 1)
                    count++;
            }
        }

        code[p] = count % 2;
    }

    printf("Hamming code: ");

    for(i = 1; i <= 21; i++)
        printf("%d", code[i]);

    printf("\n");

    return 0;
}
