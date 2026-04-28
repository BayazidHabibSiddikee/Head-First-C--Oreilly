#include <stdlib.h>
#include <stdio.h>
#include <string.h>
typedef struct island{
	char *name;
	char *opens;
	char *closes;
	struct island *next;
}island;

void display(island *start){
	island *i = start;
	for (;i != NULL; i = i->next){
		printf("Name: %sopen: %s-%s\n",i->name,i->opens,(*i).closes);
	}
}
island *create(char *name){ //char *name a shit -_- Im working for
	island *i = malloc(sizeof(island));
	i->name = strdup(name);
	i->opens = "9:00";
	i->closes = "17:00";
	i->next = NULL;
	return i;
	//free(i);
}

int main(){
	char name[40];
	fgets(name,40,stdin);
	island *p = create(name);
	display(p);
	
	char name1[40];
	fgets(name1,40,stdin);
	island *p1 = create(name1);
	display(p1);
}
