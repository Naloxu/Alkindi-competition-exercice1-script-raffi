#ifndef CURSOR_H
#define CURSOR_H

#include <windows.h>
#include <stdio.h>
#include <stdbool.h>

// --- Mouse movement ---
void cursor_moveUp();    // Move cursor 1 pixel up
void cursor_moveDown();  // Move cursor 1 pixel down
void cursor_moveLeft();  // Move cursor 1 pixel left
void cursor_moveRight(); // Move cursor 1 pixel right

// --- Cursor position ---
void cursor_setPos(POINT pos); // Set cursor to a specific position
POINT cursor_getPos();         // Get current cursor position

// --- Mouse clicks ---
void cursor_leftDown(); // Press left mouse button
void cursor_leftUp();   // Release left mouse button

#endif // CURSOR_H