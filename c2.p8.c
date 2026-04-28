#include <stdio.h>
int main(){
	char masked_raider[] = "Alive";
	char *jimmy = masked_raider;
	printf("Masked raider is %s, Jimmy is %s\n", (masked_raider + 1),
	jimmy);
	printf(jimmy);
	//printf(2);
}
