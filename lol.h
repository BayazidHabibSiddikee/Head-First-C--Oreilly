void encrypt(char *m){
	while (*m){
		*m = *m ^ 31;
		m++;
	}
}

void decrypt(char *n){
	while (*n){
		*n = *n ^ 31;
		n++;
	}
}
