#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(){
	printf("This is currently on c9.p4b....");
	sleep(2);
	printf("Wanna switch!!\n");
	sleep(2);
	system("@cls||clear");
	sleep(2);
	printf("Switching to c9.p4a.....");
	printf(".......\n.....\n....\n..\n.");
	sleep(2);
	
	char *my_env[] = {"JUICE=Peach and Apples",NULL};
	execle("./dinner","dinner","4",NULL,my_env);
	return 0;
}
