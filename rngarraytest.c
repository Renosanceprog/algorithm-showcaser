//
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <windows.h>

#define ARRAY_SIZE 20

//Generators
int rng(int min, int max);
void rag();

//utils
void printelements(int active1, int active2);

//sorting algs
void bubblesort();

int elements[ARRAY_SIZE];

int main(){
    srand(time(NULL));
    rag();

    printelements(-1,-1);
    system("pause");
    bubblesort();
    return 0;

    
}

void rag()
{
    int min = 1, max = 100;
    for (size_t i = 0; i < ARRAY_SIZE; i++)
    {
        elements[i] = rng(min,max);
    }
}

int rng(int min, int max){
    int randomNum = (rand() % (max - min + 1)) + min;
    return randomNum;
}

void printelements(int active1, int active2){
    printf("\033[H");
    for (size_t j = 0; j < ARRAY_SIZE; j++)
    {
        if (j == active1 || j == active2) {
            printf("\033[32m"); // \033[32m turns the text GREEN
        } else {
            printf("\033[0m");  // \033[0m resets text to DEFAULT
        }
        printf("[#%2d]: %3d ", j+1, elements[j]);
        int bars = (elements[j]/2.0);
        for (size_t k = 0; k < bars; k++)
        {
            printf("#");
        }
        if (elements[j]%2!=0)
        {
            printf(":");
        }
        printf("\033[K\033[0m\n");
    }
}

void bubblesort(){
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        int swapped = 0;
        for (size_t j = 0; j < ARRAY_SIZE -i -1; j++)
        {
            printelements(j,j);
            if (elements[j] > elements[j+1])
            {
                int temp = elements[j+1];
                elements[j+1] = elements[j];
                elements[j] = temp;
                swapped++;
            }


        }
        if (swapped == 0) {
            break; 
        }
        Beep(400 + (i * 20), 50);
        printelements(-1,-1);
        //usleep(50000);
    }
    
}