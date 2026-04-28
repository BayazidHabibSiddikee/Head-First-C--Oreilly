#include <stdio.h>
int main(){
	char name[40];
	scanf("%39s",name);
	printf(name);
	
	char ln[10];
	printf("Enter last name");
	fgets(ln,sizeof(ln),stdin);
	printf(ln);
	return 0;
}
