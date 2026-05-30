#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <strings.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <error.h>
//my extras
#include <errno.h>
#include <fcntl.h>
/*one which remotedly opens an output file, locally opens an input file
and copies the input file to the output file and close both files. This program when linked with the
client framework should yield a binary rclient1*/

// ./reclient1 input output 
int main(int argc, char* argv[]){
    char buf = " "; //for copying later
    int readval;
	if (argc != 3){
        printf("invalid args in entry");
        exit(1);
    }
    int localfd = open(argv[1], O_RDWR, 0);
    if (localfd == -1){
        perror("local open failed in entry");
        //$$$exit(1);
    }
    //using append to make testing simpler 
    int remotefd = rp_open(argv[2], O_RDWR | O_CREAT |O_APPEND, 0777);
    if (remotefd == -1){
        perror("remote open failed in entry");
        //$$$exit(1);
    }
    //go through and read them all
    readval = read(localfd, &buf, 1); //read local
    while(readval > 0){
        rp_write(remotefd, &buf, 1); //write into remote bit by bit
    }
    //check error
	if(readval == -1){ 
	    perror("local read failed in entry");
        //$$$exit(1);
	}
    //close local
    if (close(localfd) == -1){
        perror("local close failed in entry");
        //$$$exit(1);
    }
    //close remote
    if (close(remotefd) == -1){
        perror("remote close failed in entry");
        //$$$exit(1);
    }
    return 0;
}