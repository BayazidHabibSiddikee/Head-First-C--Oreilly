#include <stdio.h>
#include <string.h>
char track[][80]={
	"I left my heart in Harvard Med School",
	"Newark, Newark - a wonderful town",
	"Dancing with a Dork",
	"From here to maternity",
	"The girl from Iwo Jima",
};
void find(char search[]){
	int i;
	for (i = 0;i<(sizeof(track)/sizeof(track[0]));i++){
		if (strstr(track[i],search))
			printf("Track %i: '%s'\n",i,track[i]);
	}
}

int main(){
	char search[80];
	printf("Search for: ");
	scanf("%s",search);
	find(search);
	return 0;
}
