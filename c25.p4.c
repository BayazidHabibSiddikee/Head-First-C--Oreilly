#include <stdio.h>
#include <string.h>
int main(){
	char *s="Hello world I dunno whats going on wait and watch";
	size_t len= strlen(s);
	printf("%i",strlen(s));
	char *t = s + len - 1;
	while (t>= s){
		printf("%c", *t);
		t = t - 1;
	}
	puts("");
	return 0;
}
