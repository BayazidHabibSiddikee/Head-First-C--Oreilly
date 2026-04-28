#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return 1;
    }
    
    int pipe1[2];  // curl → grep
    
    if (pipe(pipe1) == -1) {
        perror("pipe");
        return 1;
    }
    
    // First child: curl
    pid_t pid1 = fork();
    if (pid1 == 0) {
        close(pipe1[0]);           // Close read end
        dup2(pipe1[1], 1);         // stdout → pipe
        close(pipe1[1]);
        
        execlp("curl", "curl", "-s", argv[1], NULL);
        perror("curl");
        exit(1);
    }
    
    // Second child: grep for titles
    pid_t pid2 = fork();
    if (pid2 == 0) {
        close(pipe1[1]);           // Close write end
        dup2(pipe1[0], 0);         // pipe → stdin
        close(pipe1[0]);
        
        execlp("grep", "grep", "-o", "<title>.*</title>", NULL);
        perror("grep");
        exit(1);
    }
    
    // Parent: close pipe and wait
    close(pipe1[0]);
    close(pipe1[1]);
    
    wait(NULL);
    wait(NULL);
    
    return 0;
}

