
#include <stdio.h>
#include <string.h>
int main(){
char data[100];
int count;

printf("enter data: ");
scanf("%99s", data);

count = strlen(data)+1;

printf("byte count: %d\n", count);
printf("frame: %d%s\n", count,data);


return 0;
}
