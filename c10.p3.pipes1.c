#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>


/* Parallel communication child-parent*/

int main() {
    int pipefd[2];  // pipefd[0] = read end, pipefd[1] = write end
    
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return 1;
    }
    
    pid_t pid = fork();
    
    if (pid == 0) {  // Child process
        close(pipefd[1]);  // Close write end (we only read)
        
        char buffer[100];
        read(pipefd[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);
        
        close(pipefd[0]);
        return 0;
    }
    
    // Parent process
    close(pipefd[0]);  // Close read end (we only write)
    
    char *message = "Hello from parent!";
    write(pipefd[1], message, strlen(message) + 1);
    
    close(pipefd[1]);
    wait(NULL);
    
    return 0;
}
