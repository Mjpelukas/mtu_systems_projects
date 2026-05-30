#include "bitsy.h" //This header includes prototypes for the proposed bit abstractions
/*Include any additional headers you require*/
#include <unistd.h> //In bitsy.h but being safe
/*You may use any global variables/structures that you like*/
#define HISTORY_SIZE 8
#define EOF_MARKER 256
/* main - czy compression implementation
* Develop a program called czy which compresses the data stream directed
* at its standard input and writes the compressed stream to its standard
* output.
*
* The compression algorithm reads the input one symbol (i.e., byte) at a
* time and compares it with each of the 8 bytes previously seen.  It also
* checks to see if the following n characters are the same as the current
* symbol.  If the byte has been previously seen, it outputs the position of
* the previous byte relative to the current position, Otherwise, the symbol
* is output as is by prefixing it with a binary one.
*
* To compile czy: make czy
* To execute: ./czy < somefile.txt > somefile.encoded
*/
int main(int argc, char* argv[]) {
	//The implementation of your encoder should go here.

	//It is recommeded that you implement the bit abstractions in bitsy.c and
	//utilize them to implement your encoder. 
	//If so, do NOT call read/write here. Instead rely exclusively on 
	//readBit, readByte, writeBit, writeByte, and flushWriteBuffer.

	//Variables
	unsigned char history[HISTORY_SIZE] = { 0 }; //Array of 0s
	int history_pos = 0;
	int history_len = 0;

	while (1) {
		unsigned short current_byte = read_byte();
		if (current_byte == EOF_MARKER) { //EOF
			break;
		}

		//Search for match in history
		int match_pos = -1;
		for (int i = 0; i < history_len; i++) {
			if (history[i] == current_byte) {
				match_pos = (history_pos - 1 - i + HISTORY_SIZE) % HISTORY_SIZE;
				break;
			}
		}

		if (match_pos >= 0) {
			//Output Recent encoding (0 + position)
			write_bit(0);
			for (int i = 2; i >= 0; i--) {
				write_bit((match_pos >> i) & 1);
			}
		}
		else {
			//Output Infrequent encoding (1 + symbol)
			write_bit(1);
			write_byte(current_byte);
		}

		//Update history
		history[history_pos] = current_byte;
		history_pos = (history_pos + 1) % HISTORY_SIZE;
		if (history_len < HISTORY_SIZE) {
			history_len++;
		}
	}

	flush_write_buffer();
	return 0; //exit status. success=0, error=-1
}
