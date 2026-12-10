#include <stdio.h>

int main()
{
    int a, b, c, d;

    printf("Enter IP address: ");
    scanf("%d.%d.%d.%d", &a, &b, &c, &d);

    if(a >= 1 && a <= 127)
        printf("Class A\n");
    else if(a >= 128 && a <= 191)
        printf("Class B\n");
    else if(a >= 192 && a <= 223)
        printf("Class C\n");    
    else if(a >= 224 && a <= 239)
        printf("Class D\n");
    else if(a >= 240 && a <= 255)
        printf("Class E\n");
    else
        printf("Invalid IP address\n");

    if(a == 127)
            printf("Type: Loopback\n");
        else if(a == 10 ||
                (a == 172 && b >= 16 && b <= 31) ||
                (a == 192 && b == 168))
            printf("Type: Private\n");
        else
            printf("Type: Public\n");

    return 0;
}
