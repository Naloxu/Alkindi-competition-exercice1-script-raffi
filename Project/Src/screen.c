#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include "screen.h"

// Check if a color is "black" based on brightness
static int isBlack(COLORREF color)
{
    int red   = GetRValue(color);
    int green = GetGValue(color);
    int blue  = GetBValue(color);

    double brightness = 0.299 * red + 0.587 * green + 0.114 * blue;

    return brightness < 200.0; // threshold for "black"
}

// Get the color of a pixel at a given position
static COLORREF getPixelColor(HDC hdcScreen, POINT pos)
{
    return GetPixel(hdcScreen, pos.x, pos.y);
}

// Capture pixels from the given 16 bit positions into 2 bytes
void screen_capturePixels(uint8_t bytes[2], POINT bitsPositions[16])
{
    HDC hdcScreen = GetDC(NULL);
    if (!hdcScreen)
    {
        printf("Failed to get screen HDC: %lu\n", GetLastError());
        return;
    }

    bytes[0] = 0;
    bytes[1] = 0;

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            POINT pos = bitsPositions[(8 * i) + j];
            int pixel = isBlack(getPixelColor(hdcScreen, pos));
            bytes[i] |= (pixel << j);
        }
    }

    ReleaseDC(NULL, hdcScreen);
}

// Test function: print black/white for given positions
void screen_test(POINT positions[18])
{
    HDC hdcScreen = GetDC(NULL);
    if (!hdcScreen)
    {
        printf("Failed to get screen HDC: %lu\n", GetLastError());
        return;
    }

    for (int i = 2; i < 18; i++)
    {
        int black = isBlack(getPixelColor(hdcScreen, positions[i]));
        printf("%d", black);
    }
    printf("\n");

    ReleaseDC(NULL, hdcScreen);
}
