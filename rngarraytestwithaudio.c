//
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <windows.h>

#define ARRAY_SIZE 49

//Generators
int rng(int min, int max);
void rag();

//utils
void printelements(int active1, int active2);

//sorting algs
void bubblesort();
void customsort();

int elements[ARRAY_SIZE];

int main(){
    srand(time(NULL));
    rag();

    printelements(-1,-1);
    system("pause");
    //bubblesort();
    customsort();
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

// Don't forget to update your prototype at the top of the file!
// void printelements(int active1, int active2);

void printelements(int active1, int active2) {
    printf("\033[H"); // Home the cursor
    
    // Note: Changed size_t to int to easily compare with our active parameters
    for (int j = 0; j < ARRAY_SIZE; j++) 
    {
        // --- THE COLOR LOGIC ---
        if (j == active1 || j == active2) {
            printf("\033[32m"); // \033[32m turns the text GREEN
        } else {
            printf("\033[0m");  // \033[0m resets text to DEFAULT
        }

        printf("[#%2d]: %3d ", j+1, elements[j]);
        
        // (Minor tweak: integer division is cleaner here than dividing by 2.0)
        int bars = (elements[j] / 2); 
        for (int k = 0; k < bars; k++)
        {
        
            printf("#");
        }
        
        if (elements[j] % 2 != 0)
        {
            printf(":");
        }
        
        // Sweep the line, reset the color (just to be safe), and drop to the next line
        printf("\033[K\033[0m\n"); 
    }
}

void bubblesort(){
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        // Optimization: Keep track if a swap happened this pass
        int swapped = 0; 

        // Changed size_t to int to match our other variables cleanly
        for (int j = 0; j < ARRAY_SIZE - i - 1; j++)
        {
            // 1. Instantly draw the screen, highlighting the two bars being compared
            printelements(j, j + 1);

            if (elements[j] > elements[j+1])
            {
                // 2. The Swap
                int temp = elements[j+1];
                elements[j+1] = elements[j];
                elements[j] = temp;
                swapped = 1;

                // 3. Play a sound based on the VALUE of the number being moved.
                // Higher numbers = higher pitch. Duration is exactly 10ms.
            }
            else
            {
                // 4. If no swap happens, Beep() doesn't fire, so we need a tiny 
                // artificial delay (10ms) so the green highlight doesn't move too fast to see.
                //usleep(10000); 
            }
        }

        // If we did a full pass and didn't swap anything, the array is already sorted!
        if (swapped == 0) {
            break; 
        }
        int pitch = 200 + (elements[i+1] * 15); 
        Beep(pitch, 10); 
    }

    // When the sort is completely finished, print one last time 
    // with -1 to remove the green highlights.
    printelements(-1, -1);
}

void customsort() {
    int left = 0;
    int right = ARRAY_SIZE - 1;

    while (left < right) {
        int min_index = left;
        int swapped = 0;

        for (int j = left; j < right; j++) {
            printelements(j, j + 1);

            // 1. THE BUBBLE PASS (Do the swap first)
            if (elements[j] > elements[j + 1]) {
                int temp = elements[j];
                elements[j] = elements[j + 1];
                elements[j + 1] = temp;
                swapped = 1;

            } else {
                // usleep(10000); 
            }

            // 2. THE TRACKER (Check the lighter number left behind)
            // Because of the step above, elements[j] is guaranteed to be the lighter number.
            if (elements[j] < elements[min_index]) {
                min_index = j;
            }

        }

        // Check the very last element in the pass, just in case it's the absolute lightest
        if (elements[right] < elements[min_index]) {
            min_index = right;
        }

        // The heaviest number is now locked at the end. Shrink the right boundary.
        right--;

        // 3. THE SNAP (Put the lightest number at the beginning)
        if (min_index != left) {
            printelements(left, min_index);
            
            int temp = elements[left];
            elements[left] = elements[min_index];
            elements[min_index] = temp;
            
            int pitch = 200 + (elements[left] * 15);
            // Beep(pitch, 30); 
            // usleep(30000);   
        }

        // The lightest number is now locked at the start. Shrink the left boundary.
        left++;

        if (swapped == 0) {
            break;
        }
        int pitch = 200 + ( 15);
        Beep(pitch, 10);
    }

    printelements(-1, -1);
}