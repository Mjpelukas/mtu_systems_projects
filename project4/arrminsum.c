//username: mjpeluka@mtu.edu
#include <stdio.h>
int main(int argc, char** argv){
   
//prep loop 
    int totalInputs;
    scanf(" %i", &totalInputs); 
    int curNum;
   
    scanf(" %i", &curNum);
    int sum = curNum;
    int min = curNum;
    int max = curNum;

 
   // loop to create the location matrixv
    for (int count = 1; count < totalInputs; count++) {
        scanf(" %i", &curNum);

        sum = sum + curNum;
        if (curNum < min){
            min = curNum;

        }
        if (curNum > max){
            max = curNum;

        }
    }
    //prrints
    printf("minimum: %i\n", min);
    printf("maximum: %i\n", max);
    printf("summation: %i\n", sum);
}