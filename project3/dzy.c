#include "bitsy.h" //This header includes prototypes for the proposed bit abstractions
/*Include any additional headers you require*/
#include <unistd.h> //In bitsy.h but being safe
/*You may use any global variables/structures that you like*/
#define HISTORY_SIZE 8
#define EOF_MARKER 256
/* main - dzy de-compression implementation
* This program decompresses a compressed stream directed at its standard input
* and writes decompressed data to its standard output.
*
* To compile dzy: make dzy
* To execute: ./dzy < somefile.encoded > somefile_decoded.txt
*/
int main(int argc, char* argv[]) {
	//The implementation of your decoder should go here.

	//It is recommeded that you implement the bit abstractions in bitsy.c and
	//utilize them to implement your decoder.
	//If so, do NOT call read/write here. Instead rely exclusively on 
	//readBit, readByte, writeBit, writeByte, and flushWriteBuffer.

	//Create variables to use
	unsigned char history[HISTORY_SIZE] = { 0 }; //Array of 0s
	int history_pos = 0;
	int history_len = 0;
	//Loop
	while (1) {
		//Read encoding type bit
		unsigned short bit = read_bit();
		if (bit == EOF_MARKER) { // EOF
			break;
		}

		unsigned char byte;
		if (bit == 1) { //If the bit is one, output the next 8 bits from the input as the decoded symbol
			//Infrequent encoding
			unsigned short symbol = read_byte();
			if (symbol == EOF_MARKER) { //EOF during padding
				break;
			}
			byte = symbol;
		}
		else { //If the bit is a zero, read the next 3-bits and output the corresponding previously output character again.
			//Recent encoding - read position
			int position = 0;
			for (int i = 0; i < 3; i++) {
				unsigned short posbit = read_bit();
				if (posbit == EOF_MARKER) { // Unexpected EOF
					return -1;
				}
				//Build up postion by reading in 1 bit at a time
				position = (position << 1) | posbit;
			}
			//Calculate actual position in history
			int actual_pos = (history_pos - 1 - position + HISTORY_SIZE) % HISTORY_SIZE;
			byte = history[actual_pos];
		}
		//Write decoded byte
		write_byte(byte);

		//Update history
		history[history_pos] = byte;
		history_pos = (history_pos + 1) % HISTORY_SIZE;
		if (history_len < HISTORY_SIZE) {
			history_len++;
		}
	}
	//Finishes off the file
	flush_write_buffer();
	return 0; //exit status. success=0, error=-1
}