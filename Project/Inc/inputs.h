#ifndef INPUTS
#define INPUTS

#include <stdbool.h>
#include <windows.h>

typedef struct HInputs
{
    HHOOK hHook;
    MSG msg;

    // Callbacks
    int  (*stopFunction)(struct HInputs*, POINT);
    POINT (*customParamFunction)(void);
    void (*customFunction)(void);

    // State
    bool isListening;
    bool error;
} HInputs;

// Initialize inputs and install keyboard hook
int inputs_INIT(HInputs *hInputs);

// Start the message loop
int inputs_startListening(HInputs *hInputs);

// Stop the message loop
void inputs_stopListening(HInputs *hInputs);

// Poll messages without blocking
void inputs_poll(HInputs *hInputs);

#endif
