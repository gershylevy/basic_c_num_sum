/*------------------------------------------------------
* Filename: num_sum.c
* Description: Check if sum of first and last number in array is equal to sum of the rest.
* Author: Gershon Levy
-------------------------------------------------------*/
#include<stdio.h>
#include<stdlib.h>
#define START_SIZE (100)
#define SIZE_JUMP (10)
#define FALSE (0)
#define TRUE (1)

int main(){
    //init
    int max_size=START_SIZE; //note this can change in the future
    int size=0;
    int minus=FALSE;
    int first_last_sum=0;
    int others_sum=0;
    int i=0;

    int* nums=(int*)malloc(max_size*sizeof(int)); //allocate space
    int temp = fgetc(stdin);

    nums[0]=0;

    do{
        //if we ran outta space
        if(max_size==size){ 
            max_size+=SIZE_JUMP;
            nums=(int*)realloc(nums,max_size*sizeof(int)); //increase space allocated
        }

        //end of number
        if(temp==' '){
            ++size;
            nums[size]=0;
            temp = fgetc(stdin);
            minus=FALSE;
            continue;
        }

        //make space for next part of number (e.g turn 12 into 120 so we could make it into 123 easier)
        nums[size]*=10;

        if(temp=='-'){
            minus=TRUE;
        }

        //add the last part of number
        if(temp!='-'&&minus==FALSE){
            nums[size]+=temp-'0';
        }

        //number is negative so do opposite
        if(temp!='-'&&minus==TRUE){
            nums[size]-=temp-'0';
        }

        temp = fgetc(stdin);
    } while (temp!='\n');

    //we didnt grow size for last number
    ++size;


    //sum of first and least
    first_last_sum=nums[0]+nums[size-1];

    //calc sum of rest
    for(i=1;i<size-1;++i){
        others_sum+=nums[i];
    }

    if(others_sum==first_last_sum){
        printf("The sum is equal\n");
    }
    
    else{
        printf("The sum is not equal\n");
    }

    //deallocate space
    free(nums);

    return 0;
}