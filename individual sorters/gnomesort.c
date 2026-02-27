//
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <windows.h>

//options
#define ARRAY_SIZE 20
int soundEnabled = 1;
int animationEnabled = 1;

//Generators
int rng(int min, int max);
void rag();

//utils
void printelements(int active1, int active2);
void playSound(int frequency, int duration, int index);
unsigned long int accesses = 0, swap = 0;

//sorting algs
void gnomesort();
void optimizedgnomesort();

//array
int elements[ARRAY_SIZE];

int main(){
    srand(time(NULL));
    rag();

    printelements(-1,-1);
    system("pause");
    optimizedgnomesort();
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
    if (animationEnabled == 0)
    {
        return;
    }
    printf("\033[H");
    printf("Acesses: %lu\nSwaps: %lu\n", accesses, swap);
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

void playSound(int frequency, int duration, int index){
    if (soundEnabled == 0) {
        return;
    }
    Beep(frequency + (index * 20), duration);
}

void gnomesort(){
    int position = 0;
    int ping = 0, pong = 0;
    while (position + 1 < ARRAY_SIZE)
    {
        accesses++;
        int i = position;
        if (elements[i] > elements[i+1])
        {
            swap++;
            int temp = elements[i+1];
            elements[i+1] = elements[i];
            elements[i] = temp;
            position--;
            if (position < 0)
            {
                position = 0;
            }
            if (ping == 0) playSound(400, 50, i);
            ping = 1;
            pong = 0;
        }
        else
        {
            position++;
            if (pong == 0) playSound(400, 50, i);
            ping = 0;
            pong = 1;
        }
        printelements(i,i);
    }
}

void optimizedgnomesort() {
    int pos = 0;
    int saved_pos = 1; // This tracks the gnome's "front line"
    int ping = 0, pong = 0;
    
    // The loop runs until the front line falls off the right edge
    while (saved_pos <= ARRAY_SIZE) {
        accesses++;
        
        // RULE 1: If he is at the start OR the pots are in order
        if (pos == 0 || elements[pos] >= elements[pos - 1]) {
            
            // Audio Logic: Only play if we just switched to moving forward
            if (pong == 0) playSound(400, 50, pos);
            ping = 0;
            pong = 1;
            
            // TELEPORT: Jump instantly back to the front line!
            pos = saved_pos;
            saved_pos++; 
        } 
        // RULE 2: They are out of order! Swap and step backward.
        else {
            swap++;
            int temp = elements[pos];
            elements[pos] = elements[pos - 1];
            elements[pos - 1] = temp;
            
            // Audio Logic: Only play if we just switched to moving backward
            if (ping == 0) playSound(400, 50, pos);
            ping = 1;
            pong = 0;
            
            pos--; // Take one step backward
        }
        
        printelements(pos, pos);
    }
}