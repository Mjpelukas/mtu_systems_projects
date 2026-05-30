// v v v  Include headers here  v v v //
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <stdio.h> //only using sprintf() and sscanf()

#define MAGIC_VALUE 0x63746172
//       struct for convenience       //
typedef struct {
    int magic; // This must have the value 0x63746172. 4 +84  =88
    int eop; // End of file pointer. 4 +80 = 84
    int block_count; // Number of entries in the block which are in-use. 4 +76 = 80
    int file_size[8]; // File size in bytes for files 1..8  4*8 = 32, 32 + 44 = 76 
    char deleted[8]; // Contains binary one at position i if i-th entry was deleted. 1*8 = 8 8+36 =44
    int file_name[8]; // pointer to the name of the file. 4*8 = 32 32+4 =36
    int next; // pointer to the next header block 4
} hdr;


//         Function prototypes        //
//my prototypes
void printfailure(char *errmessage);
void printfailure(char* fileName);
int checkFileExistence(char* fileName);
int createArchive(char * archiveName);
int checkValidArchive(int fd);
char* filePointerToName(int fd, int filePtr)
//Given prototypes

int validate_args(int argc, char** argv);
int handle_append(char* archive_name, char** file_list);
int handle_delete(char* archive_name, char* file);
int add_file_to_archive(int fd, hdr* block_header, int hdrOffset, char* fileName); //added offset and file name
void make_new_header(int fd, hdr* block_header); //I made this one
int get_next_header(int fd, hdr* block_header);
int main(int argc, char**argv);
