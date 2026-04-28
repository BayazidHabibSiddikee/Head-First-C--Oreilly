#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>

int listener_d;

/* Helper to map signals to functions */
int catch_signal(int sig, void (*handler)(int)) {
    struct sigaction action;
    action.sa_handler = handler;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    return sigaction(sig, &action, NULL);
}

/* Closes the socket and exits when you hit Ctrl+C */
void handle_shutdown(int sig) {
    if (listener_d) close(listener_d);
    fprintf(stderr, "\nServer shutting down... Bye!\n");
    exit(0);
}

void error(char *msg) {
    fprintf(stderr, "%s: %s\n", msg, strerror(errno));
    exit(1);
}

/* Standard socket opening boilerplate */
int open_listener_socket() {
    int s = socket(PF_INET, SOCK_STREAM, 0);
    if (s == -1) error("Can't open socket");
    return s;
}

/* Binds and sets REUSE so you can restart the server instantly */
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

/* Helper to send text to the client */
int say(int socket, char *s) {
    return send(socket, s, strlen(s), 0);
}

/* Reads from client and trims \r and \n */
int read_in(int socket, char *buf, int len) {
    int c = recv(socket, buf, len - 1, 0);
    if (c > 0) {
        buf[c] = '\0';
        while (c > 0 && (buf[c-1] == '\n' || buf[c-1] == '\r')) {
            buf[--c] = '\0';
        }
    }
    return c;
}

/* The actual conversation logic for the Child process */
void handle_client(int connect_d) {
    char buf[255];
    if (say(connect_d, "Internet Knock-Knock Protocol v1.0\r\nKnock-Knock!!!\r\n> ") != -1) {
        read_in(connect_d, buf, sizeof(buf));
        
        if (strncasecmp("Who's there?", buf, 12) == 0) {
            say(connect_d, "Oscar\r\n> ");
            read_in(connect_d, buf, sizeof(buf));
            
            if (strncasecmp("Oscar who?", buf, 10) == 0) {
                say(connect_d, "Oscar pasta, I'm hungry!\r\n");
            } else {
                say(connect_d, "Fail: You should say 'Oscar who?'!\r\n");
            }
        } else {
            say(connect_d, "Fail: You should say 'Who's there?'!\r\n");
        }
    }
    close(connect_d);
}

int main(int argc, char *argv[]) {
    // 1. Setup Signal Handlers
    catch_signal(SIGINT, handle_shutdown);
    // This cleans up "Zombie" processes automatically
    catch_signal(SIGCHLD, SIG_IGN); 

    // 2. Open and Start Listening
    listener_d = open_listener_socket();
    bind_to_port(listener_d, 30000);
    if (listen(listener_d, 10) == -1) error("Can't listen");

    struct sockaddr_storage client_addr;
    unsigned int address_size = sizeof(client_addr);
    puts("Waiting for connection on port 30000...");

    while (1) {
        int connect_d = accept(listener_d, (struct sockaddr *)&client_addr, &address_size);
        if (connect_d == -1) continue;

        // 3. FORK!
        pid_t pid = fork();
        
        if (pid == 0) { // I AM THE CHILD
            close(listener_d); // Child doesn't need the listener
            handle_client(connect_d);
            exit(0); // Child process finishes here
        }

        // I AM THE PARENT
        close(connect_d); // Parent doesn't need this specific client socket
    }
    return 0;
}
