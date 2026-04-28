#include <stdio.h>
#include <string.h>

int main(){
	char track[][80]={
		"I left my heart in Harvard Med School",
		"Newark, Newark - a wonderful town",
		"Dancing with a Dork",
		"From here to maternity",
		"The girl from Iwo Jima",
	};
	if (strstr(track[1],"own"))
		printf("It does babes");
	return 0;
}
