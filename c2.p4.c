#include <stdio.h>
int main(){
	int con[] = {1,2,3};
	int *choice = con;
	for (int i=0;i<3;i++){
		printf("%i",choice[i]);
	}
	con[0] = 2;
	con[1] = con[2];
	con[2] = *choice;
	printf("I'm going to pick contestant %i\n",con[2]);
	for (int i=0;i<3;i++){
		printf("%i",con[i]);
	}
	return 0;
}
