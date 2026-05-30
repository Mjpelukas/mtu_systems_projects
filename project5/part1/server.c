//includes from inet_rstream2.c
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
//my includes
#include <errno.h>
#include <fcntl.h>
//defines for the calls
#define open_call 1 
#define close_call 2 
#define read_call 3 
#define write_call 4 
#define seek_call 5 

/**
 * Function: extractInt
 * takes descriptor for the connection
 * extracts the int from the connection
 * returns the int
 */
/*int extractInt(int conn){
    char buff[4] = "";
	int retInt = 0;
	if(read(conn, buff, 4) < 0) {
        perror("Error Extracting Int From Conn"); 
    }
    //writes into the int
	retInt = bcopy(buff, &retInt, sizeof(int));
    return retInt;
}
*/
/*
* function: handle_open 
* takes in the socket descriptor, reads the message
* unmarshalls the message, performs the remote proceedure
* then sends back a response over the socket
*/
int handle_open(int conn) {
    //buffer to receive message will probably be unused
    char msgBuf[1024];
    int bytesRead;
    
    /*OPCODE ALREADY READ
    //read the first byte (opcode)
    bytesRead = read(conn, msgBuf, 1);
    if (bytesRead != 1 || msgBuf[0] != 1) {
        perror("Error Reading flags")
        //$$$exit(1);
    }
    */

    //read flags (int)
    int flags;
    bytesRead = read(conn, &flags, sizeof(flags));
    if (bytesRead != sizeof(flags)) {
        perror("Error Reading flags in rp_open");
        //$$$exit(1);
    }
    
    //read mode (int)
    int mode;
    bytesRead = read(conn, &mode, sizeof(mode));
    if (bytesRead != sizeof(mode)) {
        perror("Error Reading mode in rp_open");
        //$$$exit(1);
    }
    
    //read pathname (null-terminated string)
    char pathname[256];  //Adjust size as needed
    int i = 0;
    do {
        bytesRead = read(conn, &pathname[i], 1);
        if (bytesRead != 1) {
            perror("Error Reading pathname in rp_open");
            //$$$exit(1);
        }
    } while (pathname[i++] != '\0' && i < sizeof(pathname)); //read pathname one byte at a time
    

    //process the open request
    int openResult = open(pathname, flags, mode);
    if (openResult == -1){
        perror("Error Performing Remote Open");
        //$$$exit(1);
    }
    int rp_errno = errno;
    
    //send response back (8 bytes total: result + errno)
    char response[8];
    bcopy(&openResult, response, sizeof(int));
    bcopy(&rp_errno, &response[4], sizeof(int));
    write(conn, response, 8);
    
    return openResult;
}

/*
* function: handle_close 
* takes in the socket descriptor, reads the message
* unmarshalls the message, performs the remote proceedure
* then sends back a response over the socket
*/
int handle_close(int conn) {
    //get the fd from socket
    int fd;
    if (read(conn, &fd, sizeof(int)) != sizeof(int)) {
        perror("Error Reading Count in rp_close");
        //$$$exit(1);
    }

    //process the close request
    int closeResult = close(fd);
    if (closeResult == -1){
        perror("Error Performing Remote close");
        //$$$exit(1);
    }
    int rp_errno = errno;

    //send response back (8 bytes total: result + errno)
    char response[8];
    bcopy(&closeResult, response, sizeof(int));
    bcopy(&rp_errno, &response[4], sizeof(int));
    //write response to socket
    write(conn, response, 8);

    return closeResult;
}

/*
* function: handle_read 
* takes in the socket descriptor, reads the message
* unmarshalls the message, performs the remote proceedure
* then sends back a response over the socket
*/
int handle_read(int conn) {
    char *dataBuf;
    int bytesRead;

    //read the file descriptor (int)
    int fd;
    if (read(conn, &fd, sizeof(fd)) != sizeof(fd)) {
        perror("Error Reading FD RP_READ");
        //$$$exit(1);
    }
    
    //read the count (int)
    int count;
    if (read(conn, &count, sizeof(count)) != sizeof(count)) {
        perror("Error Reading Count in RP_READ");
        //$$$exit(1);
    }
    
    // Allocate buffer for the data
    dataBuf = malloc(count);

    //process the read request
    int readResult = read(fd, dataBuf, count);
    if (readResult == -1){
        perror("Error Performing Remote Read");
        //$$$exit(1);
    }
    int rp_errno = errno;

    //send response back (8 bytes total: result + errno) + dataBuf
    char* response = malloc(8 + readResult);
    bcopy(&readResult, response, sizeof(int));
    bcopy(&rp_errno, &response[4], sizeof(int));
    //copy in dataBuf based on how much was actually read
    bcopy(dataBuf, &response[8], readResult); 
    //write whole response out to socket
    write(conn, response, 8 + readResult); 
    
    //free memory
    free (dataBuf);
    free (response);

    return readResult;
}

/*
* function: handle_write 
* takes in the socket descriptor, reads the message
* unmarshalls the message, performs the remote proceedure
* then sends back a response over the socket
*/
int handle_write(int conn) {
    char *dataBuf;
    int bytesRead;
    char garbage[1]; 
    int numgarbagebytes = 0;
    //read the file descriptor (int)
    int fd;
    if (read(conn, &fd, sizeof(fd)) != sizeof(fd)) {
        perror("Error Reading FD IN RP_Write");
        //$$$exit(1);
    }
    
    //read the count (int)
    int count;
    if (read(conn, &count, sizeof(count)) != sizeof(count)) {
        perror("Error Reading Count IN RP_write");
        //$$$exit(1);
    }
    
    // Allocate buffer for the data
    dataBuf = malloc(count);
    if (!dataBuf) {
		perror("ERROR MALLOC FAILED IN RP_Write");
        //$$$exit(1);
    }
    
    // Read the actual data, only need up to count
    bytesRead = read(conn, dataBuf, count);
    if (bytesRead < 0) {
        perror("ERROR READING BUF");
        //$$$exit(1);
    }

    //clear out anything for compatibility with people who send the whole buf
    while (recv(conn, garbage, 1, MSG_DONTWAIT) > 0){
        numgarbagebytes++;
    }
    //printf("%d", garbagebytes);
    // Process the write request
    int writeResult = write(fd, dataBuf, count);
    if (writeResult == -1){
        perror("Error Performing Remote Write");
        //$$$exit(1);
    }
    int rp_errno = errno;
    //create response
    char response[8];
    bcopy(&writeResult, response, sizeof(int));
    bcopy(&rp_errno, &response[4], sizeof(int));
    //send response
    write(conn, response, 8);
    //free allocated memory
    free(dataBuf);
    return writeResult;
}


/*
* function: handle_seek
* takes in the socket descriptor, reads the message
* unmarshalls the message, performs the remote proceedure
* then sends back a response over the socket
*/
int handle_seek(int conn) {
    //get the fd from socket
    int fd;
    if (read(conn, &fd, sizeof(int)) != sizeof(int)) {
        perror("Error Reading FD in rp_seek");
        //$$$exit(1);
    }

    //get the offset from socket
    int offset;
    if (read(conn, &offset, sizeof(int)) != sizeof(int)) {
        perror("Error Reading Count in rp_seek");
        //$$$exit(1);
    }
    //get the whence from socket
    int whence;
    if (read(conn, &whence, sizeof(int)) != sizeof(int)) {
        perror("Error Reading Count in rp_seek");
        //$$$exit(1);
    }

    //process the close request
    int seekResult = lseek(fd, offset, whence);
    if (seekResult == -1){
        perror("Error Performing Remote seek");
        //$$$exit(1);
    }
    int rp_errno = errno;

    //send response back (8 bytes total: result + errno)
    char response[8];
    bcopy(&seekResult, response, sizeof(int));
    bcopy(&rp_errno, &response[4], sizeof(int));
    //write response to socket
    write(conn, response, 8);

    return seekResult;
}

int main(int argc, char *argv[]){
    //###START CODE FROM inet_rstream2.c
	int listener, conn, length;
	struct sockaddr_in s1, s2;
	
	listener = socket( AF_INET, SOCK_STREAM, 0 );
	
	bzero((char *) &s1, sizeof(s1));
	s1.sin_family = (short) AF_INET;
	s1.sin_addr.s_addr = htonl(INADDR_ANY);
	s1.sin_port = htons(0); /* bind() will gimme unique port. */
	bind(listener, (struct sockaddr *)&s1, sizeof(s1));

	length = sizeof(s1);
	getsockname(listener, (struct sockaddr *)&s1, &length);
	//printf("RSTREAM:: assigned port number %d\n", ntohs(s1.sin_port));

	listen(listener,1);
	length = sizeof(s2);

    while (1==1) {
        conn=accept(listener, (struct sockaddr *)&s2, &length);
        //printf("\n\nRSTREAM:: data from stream:\n");
    //###END CODE FROM inet_rstream2.c
        if (fork() == 0){
            //not needed in child so close
            close(listener);

            //read in the opcode
            int opcode = 0;
            int readval = 0; //holds the value of read
            readval = read(conn, &opcode,1);
            if (readval < 0){
                perror("ERROR READING OPCODE");
            }
            //while we don't reach end or see error
            while(readval > 0){
                //passes off the operation to a function
                switch (opcode){
                case open_call:
                    handle_open(conn);
                    break;
                case close_call:
                    handle_close(conn);
                    break;
                case read_call:
                    handle_read(conn);
                    break;
                case write_call:
                    handle_write(conn);
                    break;
                case seek_call:
                    handle_seek(conn);
                    break;
                }
                //set up for next loop
                readval = read(conn, &opcode,1);
                if (readval < 0){
                //if (read(conn, &opcode, 1) < 0){
                perror("ERROR READING OPCODE");
                }
            }
            close(conn);
            //child exits successfully
            exit(0);
        }
    }
    return 0;
}

/* FOR NOT READ FULL BUF
    // Read the actual data
    while (totalRead < count) {
        bytesRead = read(conn, dataBuf + totalRead, count - totalRead);
        if (bytesRead <= 0) {
            perror("ERROR MALLOC FAILED IN RP_CLOSE");
            //$$$exit(1);
        }
        totalRead += bytesRead;
    }
 */   

/* 
PUT BACK IN IF GIVING UP ON CROSS CLIENT COMPATIBILITY
ON CLIENT END
char finishingSignal = 69; //arbitrary char that matches in server.
	write(sock, &finishingSignal, 1); //send signal so server knows client is done


//ON SERVER END
if (read(conn, &opcode, 1) < 0){
                perror("ERROR READING OPCODE");
            }
            //while we don't read the finishing signal
            while(opcode != 69){
*/