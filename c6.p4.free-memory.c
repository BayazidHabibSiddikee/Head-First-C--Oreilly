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
		printf("Name: %s\topen: %s-%s\n",i->name,i->opens,(*i).closes);
	}
}

void release(island *start){
	island *i = start;
	island *next = NULL;
	for (;i != NULL; i = next){
		next = i->next;
		free(i->next);
		free(i);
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
	/*
	char name[40];
	fgets(name,40,stdin);
	island *p = create(name);
	display(p);
	*/
	island *start = NULL;
	island *i= NULL;
	island *next =NULL;
	char name[80];
	
	for (;fgets(name,80,stdin) != NULL;i = next){
		next = create(name);
		if (start ==NULL)
			start = next;
		if (i != NULL)
			i->next = next;
	}
	display(start);
	release(start);
}
