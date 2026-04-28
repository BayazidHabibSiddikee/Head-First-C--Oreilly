#include <stdio.h>

typedef union {
	float weight;
	int count;
} cupcake;

int main(){
	cupcake order = {5,.count=2}; //first value is float not int
	printf("Cupcakes quantity: %i\n%f", order.count,order.weight); //change here or in designation
}
