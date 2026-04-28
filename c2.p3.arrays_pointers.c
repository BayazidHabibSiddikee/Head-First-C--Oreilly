/*
 * Arrays are typically pointers!!
 * I learned it today
 */
#include <stdio.h>
int main(){
	char array[] = "Hello world what's up";
	printf("%s\n",array);
	puts("Let's check if it's a pointer\n");
	printf("%p\n","Hello");
	printf("%p\n",array);
	printf("%p\n",s);
}
