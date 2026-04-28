#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return 1;
    }
    
    int pipefd[2];
    
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return 1;
    }
    
    pid_t pid = fork();
    
    if (pid == 0) {  // Child: runs curl
        close(pipefd[0]);  // Close read end
        
        // Redirect stdout to pipe write end
        dup2(pipefd[1], 1);
        close(pipefd[1]);
        
        // Fetch webpage
        execlp("curl", "curl", "-s", argv[1], NULL);
        
        perror("execlp");
        exit(1);
    }
    
    // Parent: reads from pipe
    close(pipefd[1]);  // Close write end
    
    printf("=== Fetching %s ===\n\n", argv[1]);
    
    char buffer[4096];
    ssize_t bytes;
    
    while ((bytes = read(pipefd[0], buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes] = '\0';
        printf("%s", buffer);
    }
    
    close(pipefd[0]);
    wait(NULL);
    
    return 0;
}
