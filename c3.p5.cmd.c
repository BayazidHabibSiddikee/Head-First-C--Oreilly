#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int ch;
    int optimize = 0;
    int engine_count = 1;       // default
    char *engine = "default";

    while ((ch = getopt(argc, argv, "oe:n:")) != -1) {
        switch (ch) {
            case 'o':
                optimize = 1;
                break;
            case 'e':
                engine = optarg;            // -e requires an argument
                break;
            case 'n':
                engine_count = atoi(optarg); // -n requires a numeric argument
                break;
            case '?':
                fprintf(stderr,
                    "Usage: %s [-o] [-e engine] [-n count] files...\n",
                    argv[0]);
                return 1;
        }
    }

    argc -= optind;   // argc now = number of non-option arguments
    argv += optind;   // argv[0] now = first non-option argument

    printf("Optimize:     %s\n", optimize ? "yes" : "no");
    printf("Engine:       %s\n", engine);
    printf("Engine count: %d\n", engine_count);
    printf("Files to process:\n");
    for (int i = 0; i < argc; i++)
        printf("  %s\n", argv[i]);

    return 0;
}
