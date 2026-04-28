#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]){
	printf("I'm from c9.p4a....\n");
	printf("Dinners: %s\n",argv[1]);
	printf("Juice: %s\n",getenv("JUICE"));
	printf("PID of this process is: %d\n",getpid());
	
	return 0;
}
