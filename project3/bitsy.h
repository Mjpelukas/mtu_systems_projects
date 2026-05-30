//Necessary Include
#include <unistd.h>
//My helper functions
int fill_read_buffer();
void flush_write_buffer_block();
//Given funcitons
unsigned short read_byte();
unsigned short read_bit();
void write_byte(unsigned char byt);
void write_bit(unsigned char bit);
void flush_write_buffer();
