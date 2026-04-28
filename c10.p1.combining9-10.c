#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <search_word>\n", argv[0]);
        return 1;
    }
    
    char *search_word = argv[1];
    
    FILE *f = fopen("results.txt", "w");
    if (!f) {
        perror("fopen");
        return 1;
    }
    
    pid_t pid = fork();
    
    if (pid == 0) {  // Child
        // Redirect stdout to file
        dup2(fileno(f), 1);
        fclose(f);
        
        // Search for files containing the word
        execlp("grep", "grep", "-r", search_word, ".", NULL);
        
        perror("execlp");
        exit(1);
    }
    
    // Parent
    fclose(f);
    wait(NULL);
    
    printf("Search complete! Check results.txt\n");
    
    return 0;
}
