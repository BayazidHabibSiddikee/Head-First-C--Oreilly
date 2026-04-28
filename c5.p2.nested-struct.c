#include <stdio.h>

struct preference {
	const char *food;
	float exercise;
};

struct fish{
	const char *name;
	const char *species;
	int teeth;
	int age;
	struct preference care;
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
	struct fish snap = {"Snappy", "Piranah", 69, 4,{"Blood",3.5}};
	catalog(snap);
	label(snap);
	printf("Food: %s",snap.care.food);
}
