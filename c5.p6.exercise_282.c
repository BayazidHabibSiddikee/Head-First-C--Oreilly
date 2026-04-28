#include <stdio.h>
typedef struct {
	const char *description;
	float value;
} swag; //swag.description;
typedef struct {
	swag *swag; //combination.swag->description
	const char *sequence;
} combination;
typedef struct {
	combination numbers; //safe.numbers.swag->description
	const char *make;
} safe;

int main(){
	swag gold = {"GOLD!", 1000000.0};
	combination numbers = {&gold, "6502"};
	safe s = {numbers, "RAMACON250"};
	printf(gold.description);
	printf("%s",numbers.swag->description);
	printf(s.numbers.swag->description);
}
