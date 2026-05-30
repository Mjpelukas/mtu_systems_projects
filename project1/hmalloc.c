#include "hmalloc.h"
#include <stdlib.h>
/*You may include any other relevant headers here.*/
#include <unistd.h> //for sbrk()
#include <stdio.h> //for printf

/*Add additional data structures and globals here as needed.*/
void *free_list = NULL;

/* traverse
 * Start at the free list head, visit and print the length of each
 * area in the free pool. Each entry should be printed on a new line.
 */
void traverse(){
   /* Printing format:
	 * "Index: %d, Address: %08x, Length: %d\n"
	 *    -Index is the position in the free list for the current entry. 
	 *     0 for the head and so on
	 *    -Address is the pointer to the beginning of the area.
	 *    -Length is the length in bytes of the free area.
	 */
	int *referencePtr = free_list; 
	int index = 0;
	//retuns if there are no entries
	if(!referencePtr){
		return;
	}
	do{
		printf("Index: %d, Address: %08x, Length: %d\n", index, referencePtr, *referencePtr); //the print
		referencePtr = (int)referencePtr + (int)*(referencePtr + 1); //assigns to the address of next entry
		index++; //increment index
	}while(referencePtr && *(referencePtr+1)); //goes on as long as there is another valid entry
	return;
}

/* hmalloc
 * Allocation implementation.
 *    -will not allocate an initial pool from the system and will not 
 *     maintain a bin structure.
 *    -permitted to extend the program break by as many as user 
 *     requested bytes (plus length information).
 *    -keeps a single free list which will be a linked list of 
 *     previously allocated and freed memory areas.
 *    -traverses the free list to see if there is a previously freed
 *     memory area that is at least as big as bytes_to_allocate. If
 *     there is one, it is removed from the free list and returned 
 *     to the user.
 */
void *hmalloc(int bytes_to_allocate){
	if(0 >= bytes_to_allocate){ //check valid size
		return 0;
	}
	int *referencePtr = free_list; //sets reference to free list
	int *previousPtr = NULL; //prepares pointer for previous entry in list
	if (referencePtr){ //if entry exists do the loop
		do{
			if(bytes_to_allocate <= referencePtr){ //if we have space use old allocated
				if(!previousPtr){
					free_list = (int) referencePtr + (int)*(referencePtr + 1); //if no previous
				}else{
					int lineCurrentNext = *(referencePtr +1); //address 1 forward
					int linkPreviousCurrent = (int) referencePtr - (int) previousPtr;
				}
				*(referencePtr + 1) = 0; //no next entry now
				void* returnPtr = (referencePtr + 2); //memeory address plus 2 words
				return returnPtr;
			}
			previousPtr = referencePtr; //give previousptr the reference pointer
			referencePtr = (int)referencePtr + (int)*(referencePtr + 1);
		}while(referencePtr && *(referencePtr+1)); //while there is an existing link to next entry
	}
	// this means there was nothing so we allocate space
	void* returnPtr = sbrk(bytes_to_allocate + 8);
	int* linkPtr = returnPtr;
	returnPtr = returnPtr + 8; //move ahead 8 bytes
	*linkPtr = bytes_to_allocate;
	*(linkPtr + 1) = 0; //set link pointer to 0 in the meta data
   return returnPtr; //placeholder to be replaced by proper return value
}

/* hcalloc
 * Performs the same function as hmalloc but also clears the allocated 
 * area by setting all bytes to 0.
 */
void *hcalloc(int bytes_to_allocate){
	if(0 >= bytes_to_allocate){ //check valid size
		return 0;
	}

	char* returnPtr = (char*)hmalloc(bytes_to_allocate);
	//loop through all the memory
	for(int i = 0; i < bytes_to_allocate; i++){
		returnPtr[i] = 0; //zeros the memory
	}
	
   return returnPtr; //placeholder to be replaced by proper return value
}

/* hfree
 * Responsible for returning the area (pointed to by ptr) to the free
 * pool.
 *    -simply appends the returned area to the beginning of the single
 *     free list.
 */
void hfree(void *ptr){
	int* linkPtr = ptr - 8; //sets to the beginning of linking/meta data
	*(linkPtr + 1) = (int)free_list - (int)linkPtr; //set link relative to the head of list
	free_list = linkPtr; //free list now points to the linking/meta data of the memory that was freed
	return;
}

/* For the bonus credit implement hrealloc. You will need to add a prototype
 * to hmalloc.h for your function.*/
void *hrealloc(void *paramPtr, int bytes_to_allocate){
	if(0 >= bytes_to_allocate){ //check valid size
		return 0;
	}
	void* returnPtr = hmalloc(bytes_to_allocate);
	int* linkPtr = returnPtr - 8; //goes to the start of the meta/linking data
	
	if(*linkPtr > bytes_to_allocate){
		*linkPtr = bytes_to_allocate; //sets to size of bytes to allocate
	}
	//swap the memory to new
	char* tempmemPtr1 = returnPtr;
	char* tempmemPtr2 = paramPtr;
	for(int i = 0; i < *linkPtr; i++){
		tempmemPtr1[i] = tempmemPtr2[i]; //writes from the paramptr into returnptr space
	}
	hfree(paramPtr); //free the old memory
	return returnPtr;
}
/*You may add additional functions as needed.*/
