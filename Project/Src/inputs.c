#include <windows.h>
#include <stdio.h>

#include "inputs.h"
#include "cursor.h"

#define MAX_INPUTS 5

static HInputs *hInputsList[MAX_INPUTS] = {0};

static void processStopListening()
{
    for (int i = 0; i < MAX_INPUTS; i++)
    {
        HInputs *handle = hInputsList[i];
        if (!handle) continue;

        if (handle->stopFunction(handle, handle->customParamFunction()))
            inputs_stopListening(handle);
    }
}

static void processCustomFunction()
{
    for (int i = 0; i < MAX_INPUTS; i++)
    {
        HInputs *handle = hInputsList[i];
        if (!handle) continue;

        handle->customFunction();
    }
}

// Keyboard hook callback function
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode < 0 || wParam != WM_KEYDOWN)
        return CallNextHookEx(NULL, nCode, wParam, lParam);

    KBDLLHOOKSTRUCT *kbStruct = (KBDLLHOOKSTRUCT *)lParam;
    switch (kbStruct->vkCode)
    {
    case VK_LEFT:
        // printf("Left Arrow Pressed\n");
        cursor_moveLeft();
        break;
    case VK_RIGHT:
        // printf("Right Arrow Pressed\n");
        cursor_moveRight();
        break;
    case VK_UP:
        // printf("Up Arrow Pressed\n");
        cursor_moveUp();
        break;
    case VK_DOWN:
        // printf("Down Arrow Pressed\n");
        cursor_moveDown();
        break;
    case 'N':
        // cursor_leftDown();
        break;
    case 'F': 
        processStopListening();
        break;
    case 'G':
        processCustomFunction();
        break;
    case VK_ESCAPE: // Exit program when ESC is pressed
        printf("Exiting the program\n");
        for (int i = 0; i < MAX_INPUTS; i++)
            if (hInputsList[i]) hInputsList[i]->isListening = false;
        PostQuitMessage(0);
        break;
    }
    return CallNextHookEx(NULL, nCode, wParam, lParam);
}

int inputs_INIT(HInputs *hInputs)
{
    // Put it in a list a static list
    for (int i = 0; i < MAX_INPUTS; i++)
    {
        if (!hInputsList[i]) 
        {
            hInputsList[i] = hInputs;
            break;
        }

    }
    // Set the keyboard hook
    hInputs->hHook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, GetModuleHandle(NULL), 0);
    if (!hInputs->hHook)
    {
        printf("Failed to install hook!\n");
        return 1;
    }

    printf("Keyboard hook installed.\n");
    return 0;
}

int inputs_startListening(HInputs *hInputs)
{
    hInputs->isListening = true;
    while (GetMessage(&hInputs->msg, NULL, 0, 0))
    {
        TranslateMessage(&hInputs->msg);
        DispatchMessage(&hInputs->msg);

        if (!hInputs->isListening) return 0;
        if (hInputs->error)
        {
            printf("An error occured inside the inputs logic.\n");
            inputs_stopListening(hInputs);
            return 1;
        }
    }
    return 0;
}

void inputs_stopListening(HInputs *hInputs)
{
    if (!hInputs) return;
    hInputs->isListening = false;
    PostQuitMessage(0);
    printf("stoped Listening\n");
}

void inputs_poll(HInputs *hInputs)
{
    while (PeekMessage(&hInputs->msg, NULL, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&hInputs->msg);
        DispatchMessage(&hInputs->msg);
    }
}
