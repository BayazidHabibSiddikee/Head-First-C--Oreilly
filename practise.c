#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct island{
	char *name;
	char *opens;
	char *closes;
	struct island *next; //creating a recursive function
}island;

void display(island *m){
	island *i = m;
	for (;i != NULL; i = i->next){
		printf("Name: %s\nopen: %s-%s\n",i->name,i->opens,(*i).closes);
	}
}

island *create(char *name){
	island *p = malloc(sizeof(island));
	p->name = strdup(name);
	p->opens = "9:00";
	p->closes= "17:30";
	p->next  = NULL;
	return p;
}

int main(){
	char name[20] = "Hello";
	island *p = create(name);
	display(p);
	
	char name1[20] = "World";
	island *q = create(name1);
	display(q);
}
