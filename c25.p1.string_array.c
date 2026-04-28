#include <stdio.h>
int main(){
	char track[][80]={
		"I left my heart in Harvard Med School",
		"Newark, Newark - a wonderful town",
		"Dancing with a Dork",
		"From here to maternity",
		"The girl from Iwo Jima",
	};
	printf("%c",track[2][3]);
	for (int i = 0;i<(sizeof(track)/sizeof(track[0]));i++){
		printf(track[i]);
		printf("\n");
	}
	printf("\n");
	
	
	char x[10]="Hello";
	printf("%s",x+3);
	
	return 0;
}
