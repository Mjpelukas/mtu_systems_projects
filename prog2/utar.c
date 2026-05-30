#include "utar.h"

/*function printfailure(char* errmessage)
* Writes error from errno to stderr
* t
*/
void printfailure(char *errmessage){
    char errbuf[255]; //for errors
    sprintf(errbuf, "Error: %s", errmessage); //sprints errno converted to the error string to the errbuf
    write(2, errbuf, strlen(errbuf)) //writes to stderr
    //exit(1);
}

/*function printerrnofail(int checker)
* Writes error from errno to stderr
* 
*/
void printerrnofail(char* fileName){
    char errbuf[255]; //for errors
    sprintf(errbuf, "File %s ,Error: %s", fileName, strerror(errno)); //sprints errno converted to the error string to the errbuf
    write(2, errbuf, strlen(errbuf)) //writes to stderr
}

/* Funciton checkFileExistence
* Checks if file exists based on the file name in the directory
*
*returns -1 if error reading
* NOTE: ONLY ACTUALLY SENDS OUT 0 becuase TERMINATES ON FAILURE
*returns 0 if file opens properly
*/
int checkFileExistence(char* fileName){
//### remove exits maybe 
    int fd; //file descriptor
    int returnVal = 0;
    //###out of time but should have switched to using int chkstatus = access(fileName, F_OK);
    fd = open(fileName, O_RDONLY, 0444); //sets to read only
    if (errno == 2){ //no file
        //close(fd); //close file
        returnVal = -1; //returns 
    } else{ //every other case
        if (fd < 0){ //major errors
            returnVal = -1; //returns 
            printerrnofail(fileName);
        }
    }
    close(fd); //close file
    return returnVal;
}

/* Function: main */
int main(int argc, char** argv) {
    
    return 0;
}

/* Function: validate_args
 *  Takes argument count argc and argument list argv
 *
 *  Use this function to perform all error checking
 *  prior to modifying the archive file 
 */
int validate_args(int argc, char** argv){
    
    return 0;
}

/* Function: handle_utar
 *  Takes an archive_name to extract the contents of
 *
 *  Write the code to extract all files from archive_name
 *  into the current directory 
 */
int handle_utar(char* archive_name){
    
    return 0;
}

/* Function: get_next_header
 *  Takes a file descriptor and header struct
 *
 *  Fill in the code to get the next header from the file referenced
 *  by fd and write the data into block_header
 */
int get_next_header(int fd, hdr* block_header){
    
    return 0;
}
