#include <stdio.h>
#include <string.h>

void reverse(char *s){
	size_t len= strlen(s);
	printf("%i",strlen(s));
	char *t = s + len - 1;
	while (t>= s){
		printf("%c", *t);
		t = t - 1;
	}
	puts("");
}

int main(){
	char *s[]={"Hello", "world"," I dunno"," whats"," going ","on wait"," and watch"};
	puts(s[4]);
	reverse(s[5]);
	char *a;
	a = s[2];
	s[2] = s[6];
	reverse(s[(15/5)]);
	puts(s[2]);
	printf("\n\n");
	for (int i=0;i<strlen(s)-1;i++){
		printf(s[i]);
	}
	return 0;
}
