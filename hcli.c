
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int s, n;
    char b[1024];
    struct sockaddr_in a = {0};

    s = socket(AF_INET, SOCK_STREAM, 0);

    a.sin_family = AF_INET;
    a.sin_port = htons(39080);
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);

    connect(s, (struct sockaddr*)&a, sizeof(a));

    send(s, "Hello Server", 12, 0);

    n = recv(s, b, sizeof(b)-1, 0);

    if(n > 0) {
        b[n] = '\0';
        printf("Server: %s\n", b);
    }

    close(s);

    return 0;
}
