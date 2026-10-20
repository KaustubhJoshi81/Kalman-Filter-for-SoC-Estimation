#include <stdbool.h>

bool Is_Initialized(volatile bool fault_flag) {
    static volatile bool is_initialized = false; // Static variable to hold the initialization state
    bool previous;
    previous = is_initialized;                  // Store the previous state before any changes

    if (fault_flag) {
        is_initialized = false;                 // Reset the initialization state if a fault is detected
    }
    else if (!is_initialized) {
        is_initialized = true;
    }
    return previous;                            // Return the previous initialization state
}