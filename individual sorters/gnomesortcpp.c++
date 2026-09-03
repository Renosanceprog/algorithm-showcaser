#include <iostream>
#include <iomanip>    // For formatting text (setw)
#include <vector>
#include <random>     // Modern C++ Random Number Generator
#include <windows.h>
#include <thread>     // For sleep_for
#include <chrono>
#include <sstream> // Needed for string stream buffering

// --- OPTIONS ---
const int ARRAY_SIZE = 49;
bool soundEnabled = true;
bool animationEnabled = true;

// --- GLOBALS ---
std::vector<int> elements(ARRAY_SIZE); // Modern C++ Array!
unsigned long int accesses = 0, swap_count = 0; // Renamed to swap_count to avoid conflicts

// --- PROTOTYPES ---
int rng(int min, int max);
void rag();
void printelements(int active1, int active2);
void playSound(int value, int duration); // Changed to accept 'value' instead of 'index'
void optimizedgnomesort();

int main() {
    // Hide the blinking console cursor for smoother animations
    std::cout << "\033[?25l"; 

    rag(); // Generate random numbers

    printelements(-1, -1);
    std::cout << "Press Enter to start sorting...\n";
    std::cin.get(); // C++ equivalent of system("pause")

    optimizedgnomesort();
    
    printelements(-1, -1);
    
    // Show the cursor again before exiting
    std::cout << "\033[?25h"; 
    return 0;
}

// ---------------------------------------------------------
// ALGORITHMS
// ---------------------------------------------------------

void optimizedgnomesort() {
    int pos = 0;
    int saved_pos = 1; 
    
    // We don't need ping/pong anymore if we beep on every step!
    
    while (saved_pos < ARRAY_SIZE) {
        accesses++;
        
        // 1. A variable to hold the sound we are ABOUT to play
        int current_val_for_sound = 0; 
        
        // --- DO THE MATH ---
        if (pos == 0 || elements[pos] >= elements[pos - 1]) {
            current_val_for_sound = elements[pos]; 
            pos = saved_pos;
            saved_pos++; 
        } 
        else {
            swap_count++;
            std::swap(elements[pos], elements[pos - 1]);
            current_val_for_sound = elements[pos]; 
            pos--; 
        }
        
        // --- DRAW THE SCREEN FIRST ---
        // Your eyes instantly see the math that just happened.
        printelements(pos, pos);
        
        // --- PLAY THE AUDIO SECOND ---
        // We use a 12-millisecond duration. It's long enough to have a pitch, 
        // but short enough to be fast. Because Beep() freezes the program for 12ms, 
        // it acts as a perfect, synced frame-rate limiter!
        playSound(current_val_for_sound, 12); 
        
        // If sound is off, we still need our frame-rate limiter
        if (!soundEnabled && animationEnabled) {
            std::this_thread::sleep_for(std::chrono::milliseconds(12));
        }
    }
}
// ---------------------------------------------------------
// UTILS & GENERATORS
// ---------------------------------------------------------

void rag() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        elements[i] = rng(1, 100);
    }
}

int rng(int min, int max) {
    // C++ MAGIC: Mersenne Twister RNG. It is mathematically 
    // far superior and more random than the old C rand() function.
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(min, max);
    return distrib(gen);
}

void printelements(int active1, int active2) {
    if (!animationEnabled) return;

    // Create an invisible memory buffer to build our frame
    std::stringstream frame;

    frame << "\033[H"; // Move cursor to top
    frame << "Accesses: " << accesses << "\nSwaps: " << swap_count << "\n\n";
    
    for (int j = 0; j < ARRAY_SIZE; j++) {
        if (j == active1 || j == active2) {
            frame << "\033[91m"; // Red
        } else {
            frame << "\033[96m"; // Cyan
        }

        // Add the numbers
        frame << "[#" << std::setw(2) << j + 1 << "]: " 
              << std::setw(3) << elements[j] << " ";
                  
        // Add the bars
        int bars = (elements[j] / 2.0);
        for (int k = 0; k < bars; k++) {
            frame << "#"; 
        }
        if (elements[j] % 2 != 0) {
            frame << ":";
        }
        
        frame << "\033[K\033[0m\n"; 
    }
    
    // Blast the entire frame to the screen in one single operation!
    std::cout << frame.str();
}

void playSound(int value, int duration) {
    if (!soundEnabled) return;
    int frequency = 300 + (value * 12); 
    
    Beep(frequency, duration); // No extra Sleep() needed here anymore!
}       