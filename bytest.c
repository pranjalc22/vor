#include <stdio.h>
#include <string.h>

int main(){

char data[100];
char ans[200];
int i,j=0;

printf("enter data: ");
scanf("%99s", data);

ans[j++] = 'F';

for(i=0; data[i]!='\0'; i++){
	if(data[i] == 'F') {
		ans[j++] = 'E';
	}
	ans[j++] = data[i];
}

ans[j++] = 'F';
ans[j] = '\0';

printf("stuffed result: %s\n", ans);

return 0;
}
