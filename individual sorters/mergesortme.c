//
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <windows.h>

#define ARRAY_SIZE 48

//Generators
int rng(int min, int max);
void rag();

//utils
void printelements(int active1, int active2);
void splitter(int left, int right);
void merger(int left, int mid, int right);

//sorting algs
void mergesort();

int elements[ARRAY_SIZE];
int temp_array[ARRAY_SIZE]; 

int main(){
    srand(time(NULL));
    rag();

    printelements(-1,-1);
    system("pause");
    mergesort();
    printelements(-1,-1);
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

void merger(int left, int mid, int right){
    int Lfinger = left, Rfinger = mid + 1, temp_index = left;

    while (Lfinger <= mid && Rfinger <= right)
    {
        if (elements[Lfinger] <= elements[Rfinger])
        {
            temp_array[temp_index] = elements[Lfinger];
            Lfinger++;
        }
        else
        {
            temp_array[temp_index] = elements[Rfinger];
            Rfinger++;
        }
        temp_index++;
    }
    while (Lfinger <= mid)
    {
        temp_array[temp_index] = elements[Lfinger];
        Lfinger++;
        temp_index++;
    }
    while (Rfinger <= right)
    {
        temp_array[temp_index] = elements[Rfinger];
        Rfinger++;
        temp_index++;
    }
    for (int i = left; i < right + 1; i++)
    {
        elements[i] = temp_array[i];
        printelements(i, i);
    }
    Beep(400 + (elements[Lfinger] * 10), 20);
}

void splitter(int left, int right){
    if (left >= right) {
        return; 
    }
    int middle = left + (right - left) / 2;
    splitter(left, middle);
    splitter(middle + 1, right);
    merger(left, middle, right);
}

void mergesort() {
    splitter(0, ARRAY_SIZE - 1);
}