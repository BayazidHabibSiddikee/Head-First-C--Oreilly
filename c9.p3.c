#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
int main(){
	char name[60];
	fgets(name,60,stdin);
	printf(name);
	char cmd[100];
	snprintf(cmd,100,"figlet %s",name);
	system(cmd);
	sleep(2); //seconds -_-
	system("fastfetch");
	sleep(2);
	
	system("figlet current time?");
	time_t now = time(NULL);
	printf(ctime(&now));
	char c[120];
	char time[40];
	strcpy(time,ctime(&now));
	sprintf(c,"figlet %s",time);
	system(c);
	sleep(3);

	system("cmatrix");
	sleep(2);
	system("@cls||clear");
	return 0;
}

