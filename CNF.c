#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char message[1024];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(11111);

    // サーバーのIPアドレス（相手のIP）を指定してください
    inet_pton(AF_INET, "133.68.46.158", &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection Failed\n");
        return -1;
    }
    printf("Connected! Type your message and press Enter.\n");

    // --- いつでも送れるループ ---
    while (1) {
        printf("Send > ");
        if (fgets(message, 1024, stdin) == NULL) break;
        
        // "exit" と打ったら終了
        if (strncmp(message, "exit", 4) == 0) break;

        send(sock, message, strlen(message), 0);
    }

    close(sock);
    return 0;
}
