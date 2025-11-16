#include "cursor.h"
#include <stdbool.h>

// Mouse movement helper
void cursor_move(int dx, int dy)
{
    POINT pos;
    if (GetCursorPos(&pos))
    {
        SetCursorPos(pos.x + dx, pos.y + dy);
    }
}

// Move the mouse by 1 pixel in each direction
void cursor_moveUp() { cursor_move(0, -1);}
void cursor_moveDown() { cursor_move(0, 1);}
void cursor_moveLeft() { cursor_move(-1, 0);}
void cursor_moveRight() { cursor_move(1, 0);}

void cursor_setPos(POINT pos)
{
    SetCursorPos(pos.x, pos.y);
}

POINT cursor_getPos()
{
    POINT pos = {0, 0};
    if (!GetCursorPos(&pos))
    {
        printf("GetCursorPos failed: %lu\n", GetLastError());
    }
    return pos;
}


// --- Mouse click helper ---
static void cursor_mouseEvent(DWORD flags)
{
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = flags;

    if (SendInput(1, &input, sizeof(INPUT)) == 0)
    {
        printf("SendInput failed: %lu\n", GetLastError());
    }
}


void cursor_leftDown() { cursor_mouseEvent(MOUSEEVENTF_LEFTDOWN); }
void cursor_leftUp() { cursor_mouseEvent(MOUSEEVENTF_LEFTUP); }
