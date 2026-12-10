
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int s, c, n;
    char b[1024];
    struct sockaddr_in a = {0};
    FILE *fp;

    fp = fopen("received.txt", "wb");

    s = socket(AF_INET, SOCK_STREAM, 0);

    a.sin_family = AF_INET;
    a.sin_port = htons(39081);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr*)&a, sizeof(a));
    listen(s, 5);

    printf("Waiting for file...\n");

    c = accept(s, NULL, NULL);

    while((n = recv(c, b, sizeof(b), 0)) > 0) {
        fwrite(b, 1, n, fp);
    }

    fclose(fp);
    close(c);
    close(s);

    printf("File received successfully\n");

    return 0;
}
