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
    int magic;
    int eop;
    int block_count;
    int file_size[8];
    char deleted[8];
    int file_name[8];
    int next;
} hdr;

//         Function prototypes        //

//my prototypes
void printfailure(char* errmessage);
void printfailure(char* fileName);
int checkFileExistence(char* fileName);

//given protoypes
int validate_args(int argc, char** argv);
int handle_utar(char* archive_name);
int get_next_header(int fd, hdr* block_header);
int main(int argc, char**argv);