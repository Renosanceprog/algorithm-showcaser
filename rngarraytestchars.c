//
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define ARRAY_SIZE 50
#define CHAR_LENGTH 4
//Generators
int rng(int min, int max);
void rag();

//utils
void printelements();

//sorting algs
void bubblesort();

char elements[ARRAY_SIZE][CHAR_LENGTH];

int main(){
    srand(time(NULL));
    rag();

    printelements();
    system("pause");
    bubblesort();
    return 0;
}

void rag()
{
    int min = 65, max = 90;
    for (size_t i = 0; i < ARRAY_SIZE; i++)
    {
        for (int j = 0; j < CHAR_LENGTH-1; j++)
        {
            elements[i][j] = rng(min,max);

        }
    }
}

int rng(int min, int max){
    int randomNum = (rand() % (max - min + 1)) + min;
    return randomNum;
}

void printelements(){
    for (size_t j = 0; j < ARRAY_SIZE; j++)
    {
        printf("[#%2d]: %5s ", j+1, elements[j]);
        printf("\n");
    }
}

void bubblesort(){
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        for (size_t j = 0; j < ARRAY_SIZE -i -1; j++)
        {
            if (strcmp(elements[j], elements[j+1]) > 0)
            {
                char temp[CHAR_LENGTH];
                strcpy(temp, elements[j+1]);
                strcpy(elements[j+1], elements[j]);
                strcpy(elements[j], temp);
            }
        }
        system("cls");
        printelements();
    }
}