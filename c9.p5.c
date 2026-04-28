#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

int main(){
	if ( execl("/sbin/ipconfig","/sbin/ipconfig",NULL)== -1)
		if (execlp("figlet","figlet","Hello",NULL) == -1){
			fprintf(stderr,"Cannot run ipconfig: %s",strerror(errno));
			return 1;
		}
	return 0;
}
