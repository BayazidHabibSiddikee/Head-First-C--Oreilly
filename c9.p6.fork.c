#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(){
	fork();
	printf("PID of this process is: %d\nAnd setting for c9.p4a..-_-",getpid());
	fork();
	char *my_env[] = {"JUICE=Peach and Apples",NULL};
	execle("./dinner","dinner","4",NULL,my_env);
	return 0;
}
