#include "ctar.h"
//!!!!!!!!! ASSUMING THAT filename points to the numbers first.


//first header is 88 bytes, rest are 80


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
* Checks if file exists basedd on the file name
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

/* function: int createArchive(char* achiveName)
* creates archive if needed and checks if archive is valid
* returns -1 if invalid and 1 otherwise (was originally returning fd decided against)
*/
int createArchive(char* archiveName){
    int archfd;
    int retVal = 1;
    if(checkFileExistence(argv[2]) < 0){
        archfd = open(archiveName, O_RDWR | O_CREAT, 0666); //0666 because I am lazy
        hdr *archivehdr;
        archivehdr = calloc(1, sizeof(*archivehdr));
        archivehdr->magic = MAGIC_VALUE; //set magic value
        //set EOP to 
        archivehdr->eop = lseek(archfd, 0, SEEK_SET) + sizeof(*archivehdr); 
        lseek(archfd, 0, SEEK_SET); //reset cursor to beginning
        write(archfd, archivehdr, sizeof(*archivehdr));
        free(archivehdr);
        
    }else{
        archfd = open(argv[2])
    }
    //check if valid
    if (checkValidArchive(archfd) < 0){
        printfailure("fails in create archive");
        exit(1);
        retVal = -1;
    }
    close(archfd);
    return retVal;
}

/* function: int checkValidArchive(int fd)
* checks if the archive is actually an archive
* returns -1 if invalid and 1 if valid aka true
*/
int checkValidArchive(int fd){
    int returnVal = 0;
    hdr *archivehdr;
    archivehdr = malloc(sizeof(*archivehdr));
    lseek(fd, 0, SEEK_SET); //reset cursor to beginning
    read(fd, archivehdr, sizeof(*archivehdr)); //read in header
    
    if(archivehdr->magic == MAGIC_VALUE){
        returnVal = 1; // says valid
    }
    free(archivehdr); //free

    if (returnVal == 0){
        printfailure("Invalid Archive");
        close(fd);
        exit(1);
        return -1
    }

    return returnVal;
}


/* Function: filePointerToName(int fd, int filePtr)
* takes the archive file descriptor and the file name pointer 
* and extracts it into a string
* fd - is the file being looked at
* returns string holding the filename 
*/
char* filePointerToName(int fd, int filePtr){
    //nameptr points to the length int
    char* nameString; //holds name
    unsigned char nameLen = 0; //holds length of name
    pread(fd, &nameLen, sizeof(char), filePtr); //grab the lenght of file name
    nameString = (char *)malloc((nameLen +1) * sizeof(char)); //extra space for null terminator
    pread(fd, nameString, nameLen, filePtr+1); //read in all but last byte of name string
    nameString[nameLen] = 0; //add null terminator
    return nameString;
} 
//how i had with offset differently and probably wrong does filePtr - 1
//File appears to point to the number before the name
/*char* filePointerToName(int fd, int filePtr){
    char* nameString; //holds name
    unsigned char nameLen = 0; //holds length of name
    pread(fd, &nameLen, sizeof(char), filePtr - 1); //grab the lenght of file name
    nameString = (char *)malloc((nameLen +1) * sizeof(char)); //extra space for null terminator
    pread(fd, nameString, nameLen, filePtr); //read in all but last byte of name string
    nameString[nameLen] = 0; //add null terminator
    return nameString;
}*/ 


/* Function: validate_args
 *  Takes argument count argc and argument list argv
 *
 *  Use this function to perform all error checking
 *  prior to modifying the archive file 
 * returns -1 on failure, 1 on '-a' and 2 on '-d'
 */
int validate_args(int argc, char** argv){
    char printbuf[256];
    char flag;
    int retval = 0;
    //cant be less than as at minimum it needs ctar, -a or -d and then an archive  
    if (argc < 3)
    {
        printfailure("invalid, not enough arguments");
        exit(1);
        return -1;
    }
    //checks again in a different way
    if ((!strcmp(argv[1], "-a")) || (!strcmp(argv[1], "-d"))){} {
        printfailure("invalid, needs append or delete flag");
        exit(1);
        return -1;
    }
    //check if -a
    if (strcmp(argv[1], "-a")){
        retval = 1;
        //check for duplicate files to add
        for (int i = 3; i < argc; i++) { //starts at first file
            for (int j = i + 1; j < argc; j++) { //doesn't run if only 1 file
                if (strcmp(argv[i], argv[j]) == 0) {
                    printfailure("ERROR: Attempt to add the same file twice: \"%s\" appears at arguments %d and %d.\n", argv[i], i, j);
                    exit(1);
                    return -1;
                }
            }
        }
    } 
        //check if -d
    if (strcmp(argv[1], "-d")){
         retval = 2;
    } 
    return retval;
}

/* Function: handle_append 
 *  Takes the archive file name and a list of files
 *  to add to this file
 *
 *  Fill in the code necessary to correctly add
 *  a header(s) and all file(s) contents of a source file
 *  to an archive file
 */
int handle_append(char* archive_name, char** file_list){
    int filefd;
    int archfd = open(archive_name);
    for (int i = 0; files_list[i] != NULL; i++) {
        const char *currentFile = file_list[i];
//!!!TODO APPEND



    }
    return 0;
}

/* Function: handle_delete 
 *  Takes the archive file name and a file name to
 *  delete from the archive
 *
 *  Fill in the code necessary to search the archive
 *  file and set the correct flag in the delete array to
 *  indicate the file should not be considered during un-taring
 */
int handle_delete(char* archive_name, char* file){
//!!!TODO DELETE
    return 0;
}

/* Function: add_file_to_archive
 *  Takes a file descriptor and a pointer to a header struct, and the offset of the header
 *  Adds File to archive
 *  Fill in the code to write all header struct contents, and
 *  all file contents which the header refers to, into the 
 *  archive file refernced by fd
 */
int add_file_to_archive(int fd, hdr* block_header, int hdrOffset, char* fileName) {
   /* int hdrSpacer = 0;
    if (hdrOffset > 0){
        hdrSpacer = 8; // if second or more header, will not have magic or eop
    }else{
        hdrOffset = 0; //must be working with first header
    }
*/
//unnecessary to do all that
    int filenum = (block_header->block_count);
    // Copy file
    int bytesRead = 0;
    unsigned char transferbyte = 0;
    int totalRead = 0;
    int fdcopying = open(fileName);
    //start writing name name length
    int nameoffset = lseek(fd, 0, SEEK_END);
    block_header->file_name = nameoffset;
    write(fd, strlen(fileName), sizeof(char)); //write size of file name
    write(fd, &fileName, strlen(fileName)); //write file name without null terminator
    do
    {   //copy one byte at a tiume
        bytesRead = read(fdcopying, &transferbyte, sizeof(char));
        write(fd, &transferbyte, sizeof(char));
        totalRead += bytesRead;
    } while (bytesRead > 0);
    block_header->file_size = totalRead; //set that for filesize
    block_header->block_count = filenum + 1 //set this to update the block count
    //###Might be error here
    //Trying to not write in eof and 
    //unnecessary to do
    //write(fd, (char *)block_header + hdrSpacer, sizeof(*block_header)- hdrSpacer); //writes the dereferenced values of the struct into the file
    
    
    //update eof at beginning of file
    int eopOffset = lseek(fd, 0, SEEK_END);
    lseek(fd, 8, SEEK_SET); //set to beginning + 8 aka EOP
    write(fd, &eopOffset, sizeof(int)); //write eopOffset to bytes 8-11

    return totalRead;
}

/* Function: make_new_header 
 *  makes a new header and fills in the previous one's relevant details to it
 *
 * returns nothing
 */
void make_new_header(int fd, hdr* block_header){
    int nextptr = lseek(fd, 0, SEEK_END); //sets to the end of file
    block_header->next = nextptr;
    char filler = 0;
    for (i = 0; i < (sizeof(*block_header) - 8); i++){
        write(fd, &filler, sizeof(char)); //zero it out one byte at a time.
    }
    return;
}

/* Function: get_next_header
 *  Takes a file descriptor and header struct
 *
 *  Fill in the code to get the next header from the file referenced
 *  by fd and write the data into block_header
 *  changes to the new header as well
 * returns the offset of the header
 * return -1 if no next header doesn't return as it terminates it
 */
int get_next_header(int fd, hdr* block_header){
    int offset = block_header->next;
    if (offset == 0){
        return -1; //no next in the header
    }
    //testing broken header
    unsigned char testingchar = 0;
    pread(fd, &testingchar, sizeof(char), offset+3); //will always be zero because there cannot be more than 8 files per block
    if(testingchar != 0){
        printfailure("Failed to get next header");
        close(fd);
        free(block_header);
        exit(1);
        offset = -1;
        return offset;
    }
    pread(fd, (char *)block_header + 8, offset); //move forward by 8 to write in proper spots avoiding magic and eop
    //remove the values of these for posterity, as they are unused in next headers
    //block_header->eop = 0;
    //block_header->magic = 0; 
    return offset;
}

/* Function: main */
int main(int argc, char** argv) {
    //sets at beginning
    errno = 0;

    int appendOrDelete = validate_args(argc, argv);
/*   int archfd = checkFileExistence(argv[2])
    if (archfd == -1){
        createArchive(argv[2]);
    }else{
        if (checkValidArchive(open(argv[2]) < 0){
            exit(1); //redundant
        }
    }
*/
    if(appendOrDelete == 1){
        if (createArchive(argv[2]) < 0){
            exit(1);
        }
        handle_append(argv[2], &argv[3]);
    }
    if (appendOrDelete ==2){
        handle_delete(argv[2], argv[3]);
    }
    return 0;
}