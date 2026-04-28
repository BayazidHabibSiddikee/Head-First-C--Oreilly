#include <stdio.h>
#include <string.h>
#include "lol.h"

//extern int pass;
int main(){
	FILE *en ;//= fopen("Encryption.txt","w"); //Making a file to write encrypted texts
	
	if (!(en = fopen("Encryption.txt","a"))){
		fprintf(stderr,"Can't open the file %s",*en);
		return 1;
	} 
	char msg[80];
	//msg[79] = '\n';
	printf("Enter messages to encrypt (Ctrl+D to stop):\n");
	while (printf("\n") && fgets(msg, 80, stdin)){
		//fprintf(en,"Message >>%s",msg);
		encrypt(msg);
		printf(msg,"\n");
		fprintf(en,"%s\n",msg);
	}
	fclose(en);
	
	//printf("\n\nLet's check what is in the Encryption.txt file\n\n");
	FILE *on;
	int ch;
	if (!(on = fopen("Encryption.txt","r"))){
		fprintf(stderr,"Can't open the file %s",*on);
		return 1;
	} 
	char msg_2[80];
	/*while ((ch = fgetc(on)) != EOF){
		printf("%c",ch); //here ch is char or int
		//printf("%c",decrypt(ch)); //Not possible
		//strcat(msg_2,ch);
	} */ //It disturbed the process as msg_2 is a pinter type
	printf("\n\n*****What's in the file*****\n\n");
	int i=1;
	while (fgets(msg_2,80,on)){
		printf("\n%i] %s", i, msg_2);
		decrypt(msg_2);
		printf(">> %s", msg_2);
		i++;
	}
	//printf(decrypt(msg_2)); //It's wrong as decrypt is void not string type
	fclose(on);
	return 0;
}
	
