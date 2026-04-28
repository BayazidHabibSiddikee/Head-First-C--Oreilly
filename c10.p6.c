#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipefd[2];
    pipe(pipefd);
    
    if (fork() == 0) {  // Child
        close(pipefd[0]);
        dup2(pipefd[1], 1);
        close(pipefd[1]);
        
        // Fetch with custom header
        execlp("curl", "curl", "-s",
               "-H", "User-Agent: MyBot/1.0",
               "https://api.github.com/users/torvalds",
               NULL);
        exit(1);
    }
    
    // Parent
    close(pipefd[1]);
    
    printf("=== GitHub User Info ===\n");
    char buffer[1024];
    ssize_t n;
    
    while ((n = read(pipefd[0], buffer, sizeof(buffer) - 1)) > 0) {
        buffer[n] = '\0';
        printf("%s", buffer);
    }
    
    close(pipefd[0]);
    wait(NULL);
    
    return 0;
}
