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
void victory_pass();

//sorting algs
void bubblesort();

int elements[ARRAY_SIZE];

int main(){
    srand(time(NULL));
    rag();

    printelements(-1,-1);
    system("pause");
    bubblesort();
    victory_pass();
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

void victory_pass() {
    // Sweep left to right across the sorted array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        
        // 1. Highlight the current bar in green
        printelements(i, i);
        
        // 2. Calculate a smoothly rising pitch.
        // We tie this to the index 'i' instead of the element value 
        // to guarantee a perfectly smooth upward scale, even if there are duplicates!
        int pitch = 300 + (i * 15); 
        
        // 3. Play the sound and pause briefly so the sweep is visible
        Beep(pitch, 20); 
        // usleep(10000); 
    }
    
    // Clear the final highlight
    printelements(-1, -1);
    
    // A satisfying double-chime to announce the program is fully complete
    Beep(1000, 300);
    Beep(1500, 500);
}