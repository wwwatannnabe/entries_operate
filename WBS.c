#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    // 1. SDE set
    char *sde_install = getenv("SDE_INSTALL");
    if (sde_install == NULL) {
        printf("Error: SDE_INSTALL is not set\n");
        return 1;
    }

    //command
    char command[512];
    char *file_path = "/home/admin/bf-sde-8.2.2/loop/test.txt";
    snprintf(command, sizeof(command), "%s/bin/bfshell -f %s > /dev/null 2>&1", sde_install,file_path);

    // 2. socket create 
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024];
    int opt = 1;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket failed");
        return 1;
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(11111); 

    // 3. �bind
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        close(server_fd);
        return 1;
    }

    printf("Server started. SDE command ready.\n");
    printf("Waiting for connection on port 11111...\n");
    fflush(stdout);

    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
    if (new_socket < 0) {
        perror("accept failed");
        close(server_fd);
        return 1;
    }

    printf("Connected! Waiting for '1' to run bfshell...\n");
    fflush(stdout);

    // 5.  loop
    while (1) {
memset(buffer, 0, sizeof(buffer));
        int valread = recv(new_socket, buffer, 1024, 0);

        if (valread <= 0) {
            printf("\nClient disconnected.\n");
            break;
        }

        buffer[strcspn(buffer, "\r\n")] = 0;
        if (strcmp(buffer, "1") == 0) {
            printf("Valid trigger '1' received. Executing command...\n");
            fflush(stdout);
            system(command);
            printf("Command finished.\n");
        } else {
            printf("Received data: '%s'.\n", buffer);
        }
        fflush(stdout);
    }

    close(new_socket);
    close(server_fd);
    return 0;
}
