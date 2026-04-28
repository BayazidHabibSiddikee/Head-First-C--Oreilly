#include <stdio.h>

struct fish{
	const char *name;
	const char *species;
	int teeth;
	int age;
};

void catalog(struct fish f){
	printf("%s is a %s with %i teeth. He is %i\n",
	f.name, f.species, f.teeth, f.age);
}

void label(struct fish m){
	printf("Name:%s\nSpecies:%s\n%i years old, %i teeth\n",
	m.name, m.species, m.teeth, m.age);
}

int main(){
	struct fish snap = {"Snappy", "Piranah", 69, 4};
	catalog(snap);
	label(snap);
	struct fish snop = {"Snoppy", "Dog", 39, 14};
	catalog(snop);
	label(snop);
	printf(snap.name);
}
