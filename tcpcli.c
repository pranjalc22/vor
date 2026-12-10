
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int s;
    char b[1024];
    size_t n, off;
    struct sockaddr_in a = {0};
    FILE *fp;

    fp = fopen("original.txt", "rb");

    s = socket(AF_INET, SOCK_STREAM, 0);

    a.sin_family = AF_INET;
    a.sin_port = htons(39081);
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);

    connect(s, (struct sockaddr*)&a, sizeof(a));

    while((n = fread(b, 1, sizeof(b), fp)) > 0) {
        off = 0;

        while(off < n) {
            int sent = send(s, b + off, n - off, 0);

            if(sent <= 0)
                return 1;

            off += sent;
        }
    }

    fclose(fp);
    close(s);

    printf("File sent successfully\n");

    return 0;
}
