#include <stdio.h>
int main(){
	int nums[]={1,2,3};
	printf("nums is at %p\n",nums);
	printf("nums is at %p\n",2[nums]);
	return 0;
}
