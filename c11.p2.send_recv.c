#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>

int listener_d;

// Helper to catch signals
int catch_signal(int sig, void (*handler)(int)) {
    struct sigaction action;
    action.sa_handler = handler;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    return sigaction(sig, &action, NULL);
}

void handle_shutdown(int sig) {
    if (listener_d) close(listener_d);
    fprintf(stderr, "\nBye!!!!\n");
    exit(0);
}

void error(char *msg) {
    fprintf(stderr, "%s: %s\n", msg, strerror(errno));
    exit(1);
}

int open_listener_socket() {
    int s = socket(PF_INET, SOCK_STREAM, 0);
    if (s == -1) error("Can't open socket");
    return s;
}

void bind_to_port(int socket, int port) {
    struct sockaddr_in name;
    name.sin_family = PF_INET;
    name.sin_port = (in_port_t)htons(port);
    name.sin_addr.s_addr = htonl(INADDR_ANY);
    int reuse = 1;
    setsockopt(socket, SOL_SOCKET, SO_REUSEADDR, (char *)&reuse, sizeof(int));
    if (bind(socket, (struct sockaddr *)&name, sizeof(name)) == -1)
        error("Can't bind to socket");
}

int say(int socket, char *s) {
    return send(socket, s, strlen(s), 0);
}

int read_in(int socket, char *buf, int len) {
    int c = recv(socket, buf, len - 1, 0);
    if (c > 0) {
        buf[c] = '\0';
        // Trim both \r and \n from the end
        while (c > 0 && (buf[c-1] == '\n' || buf[c-1] == '\r')) {
            buf[--c] = '\0';
        }
    }
    return c;
}

int main(int argc, char *argv[]) {
    catch_signal(SIGINT, handle_shutdown);
    listener_d = open_listener_socket();
    bind_to_port(listener_d, 30000);
    listen(listener_d, 10);

    struct sockaddr_storage client_addr;
    unsigned int address_size = sizeof(client_addr);
    char buf[255];

    puts("Waiting for connection...");

    while (1) {
        int connect_d = accept(listener_d, (struct sockaddr *)&client_addr, &address_size);
        if (connect_d == -1) continue;

        if (say(connect_d, "Internet Knock-Knock Protocol\r\nKnock-Knock!!!\r\n> ") != -1) {
            read_in(connect_d, buf, sizeof(buf));
            
            if (strncasecmp("Who's there?", buf, 12) == 0) {
                say(connect_d, "Oscar\r\n> ");
                read_in(connect_d, buf, sizeof(buf));
                
                if (strncasecmp("Oscar who?", buf, 10) == 0) {
                    say(connect_d, "Oscar pasta, I'm hungry!\r\n");
                } else {
                    say(connect_d, "You should say 'Oscar who?'!\r\n");
                }
            } else {
                say(connect_d, "You should say 'Who's there?'!\r\n");
            }
        }
        close(connect_d);
    }
    return 0;
}
