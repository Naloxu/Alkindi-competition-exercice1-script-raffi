#ifndef PUZZLE
#define PUZZLE

#include <windows.h>
#include "inputs.h"

#define MAX_BYTES 1000

typedef struct
{
    POINT bitsPositions[16];     // Positions of the bits to analyze
    POINT imageStart;            // Top-left corner of the area
    POINT imageEnd;              // Bottom-right corner of the area
    POINT currentAnalyserPos;    // Current position during analysis
    int areaSize;                // Size of the area to analyze
} ImageAnalyser;

// Start solving the puzzle
void puzzle_start(HInputs *inputsHandle, POINT positions[18]);

// Analyze the image and fill original/scrambled arrays
void puzzle_analyseImage(ImageAnalyser *image);

// Print analyzed images (for debugging)
void puzzle_printImages(void);

// Compute the permutation that restores the pixels (0 = even, 1 = odd)
void puzzle_getPermutation(int perm[8], int rowParity);

// Print the found permutations
void puzzle_printPermutations(int permA[8], int permB[8]);

#endif
