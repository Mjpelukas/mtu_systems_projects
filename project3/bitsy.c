#include "bitsy.h"
#include <unistd.h>
/* Add any global variables or structures you need.*/
//Defines
#define BLOCK_SIZE 1024
#define EOF_MARKER 256
//Read buffer management
unsigned char read_buffer[BLOCK_SIZE];
int read_buffer_pos = BLOCK_SIZE;  //Start at BLOCK_SIZE to trigger initial read
int read_buffer_size = 0;
int current_bit_pos = 8;  //Start at 8 to trigger initial byte read
unsigned char current_byte = 0; //The byte read in

//Write buffer management
unsigned char write_buffer[BLOCK_SIZE];
int write_buffer_pos = 0;
unsigned char write_byte_buffer = 0;
int write_bit_count = 0;

//My Helper Functions
/* Function: fill_read_buffer()
* handles the block reads
* Return: the value of read, read into read_buffer 
*/
int fill_read_buffer() {
	read_buffer_size = read(0, read_buffer, BLOCK_SIZE);
	read_buffer_pos = 0;
	return read_buffer_size;
}

/* Function: flush__buffer_block()
* handles the block writes
* Return: N/A
*/
void flush_write_buffer_block() {
	if (write_buffer_pos > 0) {
		write(1, write_buffer, write_buffer_pos);
		write_buffer_pos = 0;
	}
}


/* read_byte
 * Abstraction to read a byte.
 * Relys on readBit.
 * Returns the byte
 */
unsigned short read_byte(){ 
	/* This function should not call read() directly.
	 * If we are buffering data in read_bit, we dont want to skip over
	 * that data by calling read again. Instead, call read_bit and 
	 * construct a byte one bit at a type. This also allows us to read
	 * 8 bits that are not necessarily byte alligned. */

	//Do NOT call read here. Instead rely on read_bit.
	
	//I suggest returning a unique value greater than the max byte value
	//to communicate end of file. We need this since 0 is a valid byte value
	//so we need another way to communicate eof. These functions are typed
	//as short to allow us to return a value greater than the max byte value.
	//return 0; //placeholder

	unsigned char byte = 0; //The byte

    for (int i = 0; i < 8; i++) {
		//Read in the bit
        unsigned short bit = read_bit();
        if (bit == EOF_MARKER) {
            return EOF_MARKER;
        }
		//Move byte to the left then append bit on the end
        byte = (byte << 1) | bit;
    }
    return byte;
}

/* read_bit
 * Abstraction to read a bit.
 * Returns the Bit
 * */
unsigned short read_bit(){
	/* This function is responsible for reading the next bit on the
	 * input stream from stdin (fd = 0). To accomplish this, keep a 
	 * byte sized buffer. Each time read bit is called, use bitwise
	 * operations to extract the next bit and return it to the caller.
	 * Once the entire buffered byte has been read the next byte from 
	 * the file. Once eof is reached, return a unique value > 255
	 *
	 */	

	//You will need to call read here

	//I suggest returning a unique value greater than the max byte value
	//to communicate end of file. We need this since 0 is a valid byte value
	//so we need another way to communicate eof. These functions are typed
	//as short to allow us to return a value greater than the max byte value.
	//return 0; //placeholder

	//Need new byte?
	if (current_bit_pos >= 8) {
	//Need new block?
		if (read_buffer_pos >= read_buffer_size) {
			if (fill_read_buffer() <= 0) {
				return EOF_MARKER;
			}
		}
		//Fetch new byte and reset position
		current_byte = read_buffer[read_buffer_pos++];
		current_bit_pos = 0;
	}
	//Masks to get the curent bit
	unsigned char bit = (current_byte >> (7 - current_bit_pos)) & 1;
	current_bit_pos++; //Update postion

	return bit;
}

/* write_byte
 * Abstraction to write a byte.
 */
void write_byte(unsigned char byt){
	/* Use writeBit to write each bit of byt one at a time. Using writeBit
	 * abstracts away byte boundaries in the output.*/

	//Do NOT call write, instead utilize writeBit()
	for (int i = 7; i >= 0; i--) {
		//Writes the bit individually
		write_bit((byt >> i) & 1); //Bitwise AND to mask off a single bit
	}

}

/* write_bit
 * Abstraction to write a single bit.
 */
void write_bit(unsigned char bit){
	/* Keep a byte sized buffer. Each time this function is called, insert the 
	 * new bit into the buffer. Once 8 bits are buffered, write the full byte
	 * to stdout (fd=1).
	 */

	//You will need to call write here eventually.

	//Move the byte bits to the left and and the bit
	write_byte_buffer = (write_byte_buffer << 1) | (bit & 1);
	write_bit_count++;
	//If full by
	if (write_bit_count == 8) {
		//Adds the byte to the write buffer
		write_buffer[write_buffer_pos++] = write_byte_buffer;
		//Reset globals
		write_byte_buffer = 0;
		write_bit_count = 0;
		
		//Write out the block if full
		if (write_buffer_pos == BLOCK_SIZE) {
			flush_write_buffer_block();
		}
	}
}

/* flush_write_buffer
 * Helper to write out remaining contents of a buffer after padding empty bits
 * with 1s.
 */
void flush_write_buffer(){
	/* This will be utilized when finishing your encoding. It may be that some bits
	 * are still buffered and have not been written to stdout. Call this function 
	 * which should do the following: Determine if any buffered bits have yet to be 
	 * written. Pad remaining bits in the byte with 1s. Write byte to stdout
	 */
	//Pad any partial byte with 1s
	if (write_bit_count > 0) {
		while (write_bit_count < 8) {
			//Reuse write_bit code but no reset because end of file
			write_byte_buffer = (write_byte_buffer << 1) | 1;
			write_bit_count++;
		}
		write_buffer[write_buffer_pos++] = write_byte_buffer;
	}
	//Write out any remaining buffered data
	flush_write_buffer_block();
}
