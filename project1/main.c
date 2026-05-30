#include "hmalloc.h"
/*You may include any other relevant headers here.*/


/*	main()
 *	Use this function to develop tests for hmalloc. You should not 
 *	implement any of the hmalloc functionality here. That should be
 *	done in hmalloc.c
 *	This file will not be graded. When grading I will replace main 
 *	with my own implementation for testing.*/
int main(int argc, char *argv[]){
	// some calls to hmalloc
	char *testPtr0 = hmalloc(10);
	char *testPtr1 = hmalloc(100);
	char *testPtr2 = hmalloc(200);
	char *testPtr3 = hmalloc(300);
	char *testPtr4 = hmalloc(500);
	// some calls to hfree
	hfree(testPtr0);
	hfree(testPtr1);
	hfree(testPtr2);
	hfree(testPtr3);
	hfree(testPtr4);
	//call traverse now to print the areas
	traverse();
	//this was in the orginital file
	return 1;
}
