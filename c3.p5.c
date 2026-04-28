#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]){
	int ch, optimize = 0;
	int engine_count = 1;
	char *engine = "default";
	while ((ch = getopt(argc, argv, "oe:n:")) != -1){
		switch(ch){
			case 'o':
				optimize = 1;
				break;
			case 'e':
				engine = optarg;
				break;
			case 'n':
				engine_count = atoi(optarg);
				break;
			case '?':
				fprintf(stderr,"Usage: %s [-o Optimize -e engine counts]",argv[0]);
				return 1;
		}
	}
	argc -= optind;
	argc += optind;
	printf("Optimise: %s\n",optimize? "yes" : "no");
	printf("Engine:       %s\n", engine);
    printf("Engine count: %d\n", engine_count);
    printf("Files to process:\n");
    for (int i = 0; i < argc; i++)
        printf("  %s\n", argv[i]);

    return 0;
}
