#include <stdio.h>
typedef struct island{
	char *name;
	char *opens;
	char *closes;
	struct island *next;
}island;

void display(island *start){
	island *i = start;
	for (;i != NULL; i = i->next){
		printf("Name: %s open: %s-%s\n",i->name,i->opens,(*i).closes);
	}
}
int main(){
	island amity = {"Amity","09:00","17:00",NULL};
	island craggy = {"Craggy","08:06","5:67",NULL};
	island shutter={"Shutter","01:56","18:00",NULL};
	
	//Link them together
	amity.next = &craggy;
	craggy.next =&shutter;
	
	//Adding new items in the middle
	island skull ={"Skull","05:23","9:45",NULL};
	craggy.next =&skull;
	skull.next = &shutter;
	//shutter.next = &amity; //Infinite loop
	display(&amity);
//	display(&craggy);
//	display(&shutter);

	return 0;
}
