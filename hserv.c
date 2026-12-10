
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int s, c, n;
    char b[1024];
    struct sockaddr_in a = {0};

    s = socket(AF_INET, SOCK_STREAM, 0);

    a.sin_family = AF_INET;
    a.sin_port = htons(39080);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr*)&a, sizeof(a));
    listen(s, 5);

    printf("Waiting for client...\n");

    c = accept(s, NULL, NULL);

    n = recv(c, b, sizeof(b)-1, 0);

    if(n > 0) {
        b[n] = '\0';
        printf("Client: %s\n", b);
        send(c, "Hello Client", 12, 0);
    }

    close(c);
    close(s);

    return 0;
}
