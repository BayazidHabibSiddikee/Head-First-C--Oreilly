#include <stdio.h>
#include <stdlib.h>
int main(){
	char name[60];
	fgets(name,60,stdin);
	printf(name);
	char cmd[100];
	snprintf(cmd,100,"figlet %s",name);
	system(cmd);
	system("fastfetch");
	system("cmatrix");
	return 0;
}
