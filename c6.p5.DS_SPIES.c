#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct node {
    char *question;
    struct node *no;
    struct node *yes;
} node;

int yes_no(char *qn) {
    char answer[10]; // Slightly larger buffer is safer
    printf("%s? (y/n): ", qn);
    fgets(answer, 10, stdin);
    return answer[0] == 'y';
}

node* create(char *question) {
    node *n = malloc(sizeof(node));
    n->question = strdup(question);
    n->no = NULL;
    n->yes = NULL;
    return n;
}

void release(node *n) {
    if (n) {
        if (n->no) release(n->no);
        if (n->yes) release(n->yes);
        if (n->question) free(n->question);
        free(n);
    }
}

int main() {
    char qn[80];
    char name[40];
    
    // Initial Tree
    node *start = create("Does the suspect have a mustache");
    start->yes = create("Vinny the Spoon");
    start->no = create("Loretta Barnsworth");
    
    node *current;
    do {
        current = start;
        while (1) {
            if (yes_no(current->question)) {
                if (current->yes) {
                    current = current->yes;
                } else {
                    printf("SUSPECT IDENTIFIED!\n");
                    break;
                }
            } else if (current->no) {
                current = current->no;
            } else {
                // Learning Logic: If we are here, we ran out of 'No' options
                printf("Who is the suspect? ");
                fgets(name, 40, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove that newline!
                
                node *yes_node = create(name);
                
                /* Create a copy of the current guess for the 'no' branch */
                node *no_node = create(current->question);
                current->no = no_node;
                current->yes = yes_node;
                
                /* Replace the current guess with a new question */
                printf("Give me a question that is TRUE for %s but FALSE for %s: ", name, current->question);
                fgets(qn, 80, stdin);
                qn[strcspn(qn, "\n")] = '\0';
                
                free(current->question); // Free the old guess string
                current->question = strdup(qn);
                break;
            }
        }
    } while (yes_no("Run again"));

    release(start);
    return 0;
}
