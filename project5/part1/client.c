//given from wstream example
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

//defines for the calls
#define open_call 1 
#define close_call 2 
#define read_call 3 
#define write_call 4 
#define seek_call 5 

//global var for socket named socketfd because example code in rpc.pdf used that
int socketfd;

//extern for entry
extern int entry(int, char**);

/*
* function rp_open
* does remote proceedure of open()
* acts the same as open()
*/
int rp_open(const char *pathname, int flags, int mode){
	//### BASED ON CODE FROM RPC.pdf
	int len;
	char * msg;
	int in_msg;
	int in_err;
	len = 1 + // this is the opcode
		sizeof(mode) + // int bytes for mode.
		sizeof(flags) + // int bytes for flags.
		strlen(pathname) + 1; // null terminated pathname
	msg = malloc(len);
	len=0; //reset to zero to fill in message
	msg[len++] = open_call; // this is the code for open.
	//### EDITED msg[len]
	bcopy(&flags,&msg[len],sizeof(flags)); len+=sizeof(flags); // move the value of flags.
	bcopy(&mode,&msg[len],sizeof(mode)); len+=sizeof(mode); // move the value of mode.
	strcpy(&msg[len],pathname); len+=strlen(pathname)+1; // put the pathname.
	printf("%s", msg);
	// This is where you can split (A).
	//message and response with server
    if (write(socketfd, msg, len) == -1){
		perror("ERROR WRITING TO SOCKET");
		//$$$exit(1);
	}

    if (read(socketfd, msg, 8) == -1){//get response
		perror("ERROR READING FROM SOCKET");
		//$$$exit(1);
	}
	
	bcopy(msg, &in_msg ,sizeof(int));
	bcopy(&msg[4],&in_err,sizeof(int));
	//free memory
	free(msg);
	//do error checkings
	errno = in_err;
	//###END CODE FROM RPC.PDF
	if(errno != 0){
		perror("Error with RP_OPEN");
		//will make exit instead if I feel like it
		//$$$exit(1);
	}

	return in_msg;
}

/*
* function rp_close
* does remote proceedure of close()
* acts the same as close()
*/
int rp_close(int fd) { 
    int len;
    char msg[sizeof(int)+1];
    int in_msg;
    int in_err;

    len = 1 + sizeof(int); //opcode + fd

    //allocate buffer for message
    //msg = malloc(len); 
	/*
    if (!msg) {
		perror("ERROR MALLOC FAILED IN RP_CLOSE");
        //$$$exit(1);
    }
*/
	//reset len
    len = 0;

    msg[len++] = close_call; //write opcode

    //use bcopy to copy the fd into the buffer
    bcopy(&fd, &msg[len], sizeof(fd));
    len += sizeof(fd);

	//message and response with server
    if (write(socketfd, msg, len) == -1){
		perror("ERROR WRITING TO SOCKET");
		//$$$exit(1);
	}

    if (read(socketfd, msg, 8) == -1){//get response
		perror("ERROR READING FROM SOCKET");
		//$$$exit(1);
	}

    //use bcopy to unpack in_msg and in_err from the result buffer
    bcopy(msg, &in_msg, sizeof(in_msg));
    bcopy(&msg[4], &in_err, sizeof(in_err));
 	//free allocated memory
    //free(msg);
	//do error checkings
    errno = in_err;
	if(errno != 0){
		perror("Error with RP_CLOSE");
		//will make exit instead if I feel like it
		//$$$exit(1);
	}
    return in_msg;
}

/*
* function rp_read
* send remote proceedure of read()
* acts the same as read()
*/
int rp_read(int fd, void *buf, int count) {
    int len;
    char msg[sizeof(int) + sizeof(int)+1];
    char *response;
    int in_msg;
    int in_err;

  /*  //calculate total message size
    len = 1 +             //this is opcode
          sizeof(fd) +    // int for fd
          sizeof(count);  //int for count
*/
    //allocate memory for message
    //msg = malloc(len);
	//reset len
    len = 0;

    //set the opcode
    msg[len++] = read_call;

    //copy fd (4 bytes) into the message
    bcopy(&fd, &msg[len], sizeof(fd));
    len += sizeof(fd);

    //copy count into the message
    bcopy(&count, &msg[len], sizeof(count));
    len += sizeof(count);
    //do the sending
    //send the message to the server
    if (write(socketfd, msg, len) == -1){
		perror("ERROR WRITING TO SOCKET");
		//$$$exit(1);
	}
    //allocate memory for the result
    response = malloc(count + 8);
    //read the result from
    if (read(socketfd, response, count + 8) == -1){
		perror("ERROR READING FROM SOCKET");
		//$$$exit(1);
	}

    //extract in_msg and in_err using bcopy
    bcopy(response, &in_msg, sizeof(in_msg));
    bcopy(&response[4], &in_err, sizeof(in_err));

    //copy the data into buf
    bcopy(&response[8], buf, in_msg); //copies in_msg amount from data in response

    //free memory
	//free(msg);
    free(response);

    //set errno and return the message size
    errno = in_err;
	if(errno != 0){
		perror("Error with RP_OPEN");
		//will make exit instead if I feel like it
		//$$$exit(1);
	}
    return in_msg;
}

/*
* function rp_write
* send remote proceedure of write()
* acts the same as write
*/
int rp_write(int fd, const void *buf, int count) {
    int len;
    char* msg;
    int in_msg;
    int in_err;

    len = 1 + //for opcode
		sizeof(fd) + //int for fd
		sizeof(count) + //int for count
		count; //bytes for 

    msg = malloc(len);
   /*
    if (!msg) {
		perror("ERROR MALLOC FAILED in RP_WRITE");
        //$$$exit(1);
    }
*/
    len = 0;
    msg[len++] = write_call;

    //use bcopy to copy fd and count
    bcopy(&fd, &msg[len], sizeof(fd));   //copy file descriptor
    len += sizeof(fd);

    bcopy(&count, &msg[len], sizeof(count)); //copy count
    len += sizeof(count);

    //copy the buffer data
    bcopy(buf, &msg[len], count);
    len += count;
	//message and response with server
    if (write(socketfd, msg, len) == -1){
		perror("ERROR WRITING TO SOCKET");
		//$$$exit(1);
	}

    if (read(socketfd, msg, 8) == -1){//get response
		perror("ERROR READING FROM SOCKET");
		//$$$exit(1);
	}


    //use bcopy to unpack in_msg and in_err from the result buffer
    bcopy(msg, &in_msg, sizeof(in_msg));
    bcopy(&msg[4], &in_err, sizeof(in_err));
 	//free allocated memory
    free(msg);
	//do error checkings
    errno = in_err;
	if(errno != 0){
		perror("Error with RP_WRITE");
		//will make exit instead if I feel like it
		//$$$exit(1);
	}
    return in_msg;
}

/*
* function rp_seek
* send remote proceedure of lseek()
* acts the same as lseek()
*/
int rp_seek(int fd, int offset, int whence) {
	//not using type 
    int len;
    char msg[1+ sizeof(int) + sizeof(int) + sizeof(int)];
    int in_msg;
    int in_err;
	//char response[8] = " ";

    len = 0;
    msg[len++] = seek_call;

    //use bcopy to copy fd and count
    bcopy(&fd, &msg[len], sizeof(fd));   //copy file descriptor
    len += sizeof(fd);

    bcopy(&offset, &msg[len], sizeof(int)); //copy offset
    len += sizeof(int);

	bcopy(&whence, &msg[len], sizeof(int)); //copy whence
    len += sizeof(int);

	//message and response with server
    if (write(socketfd, msg, len) == -1){
		perror("ERROR WRITING TO SOCKET");
		//$$$exit(1);
	}

    if (read(socketfd, msg, 8) == -1){//get response
		perror("ERROR READING FROM SOCKET");
		//$$$exit(1);
	}
    //use bcopy to unpack in_msg and in_err from the result buffer
    bcopy(msg, &in_msg, sizeof(in_msg));
    bcopy(&msg[4], &in_err, sizeof(in_err));

	//do error checkings
    errno = in_err;
	if(errno != 0){
		perror("Error with RP_SEEK");
		//will make exit instead if I feel like it
		//$$$exit(1);
	}
    return in_msg;
}

/*The main program of client.c is called entry, and it should strip of the
first two arguments, print them to stdout and call the function main, passing newly formed argv array
that does not contain the first two arguments.
*/
int main(int argc, char **argv){
	//check args
    if (argc < 4) {
        printf("Not enough arguments.\n");
        return 1;
    }

    //allocate space for the new argv array
    int newArgc = argc - 2; //excluding 2nd and 3rd arguements
    char **newArgv = (char **)malloc(newArgc * sizeof(char *));
    if (!newArgv) {
        perror("Memory allocation failed");
        return 1;
    }

    //copy the argv array skipping the first two arguements
    int j = 0;
    for (int i = 0; i < argc; i++) {
        if (i == 1 || i == 2){
			//prints the first two args to stdout
			printf("%s\n", argv[i]);
			continue;
		}
        newArgv[j++] = argv[i];
    }

    //###FROM THE IN-CLASS CODE
    char *remhost; unsigned short remport;
	int sock;
	struct sockaddr_in remote;
	struct hostent *h;

	remhost = argv[1]; //hostname 
	remport = atoi(argv[2]); //port

	sock = socket(AF_INET, SOCK_STREAM, 0);

	bzero((char *) &remote, sizeof(remote));
	remote.sin_family = (short) AF_INET;

	h = gethostbyname(remhost);
    //coppy address to socket address
	bcopy((char *)h->h_addr, (char *)&remote.sin_addr, h->h_length);
	remote.sin_port = htons(remport);

    //actually connect
	connect(sock, (struct sockaddr *)&remote, sizeof(remote));
	socketfd = sock; //makes sock usable globally
    //###END INCLASS CODE
    
	//run entry
	entry(newArgc, newArgv);

	close(sock);
	
	//free stuff
	free(newArgv);
	return 0;
}
