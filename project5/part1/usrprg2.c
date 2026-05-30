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
/*The second program should open a local file as output
and a remote file as input. It should seek the remote file to position 10 and copy the rest to the local
file. */

// ./reclient2 input output 
int main(int argc, char* argv[]){
    char buf = " "; //for copying later
    int readval;
	if (argc != 3){
        printf("invalid args in entry");
        exit(1);
    }
    //set up remote file descriptor
    int remotefd = rp_open(argv[1], O_RDWR, 0);
    if (remotefd == -1){
        perror("remote open failed in entry");
        //$$$exit(1);
    }
    //using append to make testing simpler 
    int localfd = open(argv[2], O_RDWR | O_CREAT |O_APPEND, 0777);
    if (localfd == -1){
        perror("local open failed in entry");
        //$$$exit(1);
    }
    
    //do the seek
    if (rp_seek(remotefd, 10, SEEK_CUR) == -1){
        perror("remote seek failed in entry");
        //$$$exit(1);
    }

    //go through and read them all
    readval = read(remotefd, &buf, 1); //read remote
    while(readval > 0){
        rp_write(localfd, &buf, 1); //write local bit by bit
    }
    //check error
	if(readval == -1){ 
	    perror("local read failed in entry");
        //$$$exit(1);
	}
    /* Apparently not closing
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
    */
    return 0;
}