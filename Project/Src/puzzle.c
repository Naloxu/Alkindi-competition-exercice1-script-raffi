#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "cursor.h"
#include "screen.h"
#include "puzzle.h"
#include "inputs.h"

#define MAX_PIXELS 256 // ajustable selon ton usage

// --- Global data ---
static uint8_t originalImage[2][MAX_PIXELS] = {0};   // [0] even, [1] odd
static uint8_t scrambledImage[2][MAX_PIXELS] = {0};  // [0] even, [1] odd
static int pixelCount = 0;
static int evenPixelCount = 0;
static int oddPixelCount = 0;
static HInputs *gInputs = NULL;
static int skipFlag = 0;

// --- Internal helpers ---
static void customFunction() {
    skipFlag = 1;
    printf("Skipping remaining pixels.\n");
}

static void checkImageBounds(ImageAnalyser *image) {
    if (image->imageStart.x > image->imageEnd.x || image->imageStart.y > image->imageEnd.y) {
        fprintf(stderr, "FATAL: Start position must be top-left.\n");
        exit(1);
    }
    int width  = image->imageEnd.x - image->imageStart.x + 1;
    int height = image->imageEnd.y - image->imageStart.y + 1;
    int area   = width * height;
    if (area >= MAX_PIXELS) {
        fprintf(stderr, "FATAL: Marked area too large.\n");
        exit(1);
    }
    image->areaSize = area;
}

static int errorChecking(ImageAnalyser *image) {
    inputs_poll(gInputs);
    if (pixelCount >= image->areaSize) {
        fprintf(stderr, "Pixel count exceeded area size: %d >= %d\n", pixelCount, image->areaSize);
        return 1;
    }

    POINT current = image->currentAnalyserPos;
    POINT cursor  = cursor_getPos();
    if (current.x != cursor.x || current.y != cursor.y) {
        printf("Cursor mismatch at (%d,%d), expected (%d,%d). Repositioning.\n",
               cursor.x, cursor.y, current.x, current.y);
        cursor_setPos(current);
        return 1;
    }
    return 0;
}

static void processPixel(ImageAnalyser *image) {
    Sleep(50);
    if (errorChecking(image) || skipFlag) return;

    uint8_t bytes[2] = {0};
    screen_capturePixels(bytes, image->bitsPositions);

    int rowParity = image->currentAnalyserPos.y % 2;
    scrambledImage[rowParity][pixelCount] = bytes[0];
    originalImage[rowParity][pixelCount]  = bytes[1];

    pixelCount++;
    if (rowParity) oddPixelCount++;
    else evenPixelCount++;

    printf("Pixel %d: scrambled(" BYTE_TO_BINARY_PATTERN "), original(" BYTE_TO_BINARY_PATTERN ")\n",
           pixelCount, BYTE_TO_BINARY(bytes[0]), BYTE_TO_BINARY(bytes[1]));
}

// --- Puzzle image analysis ---
void puzzle_analyseImage(ImageAnalyser *image) {
    cursor_setPos(image->imageStart);
    cursor_leftDown();

    for (int y = image->imageStart.y; y <= image->imageEnd.y; y++) {
        image->currentAnalyserPos.y = y;
        for (int x = image->imageStart.x; x <= image->imageEnd.x; x++) {
            image->currentAnalyserPos.x = x;
            cursor_setPos(image->currentAnalyserPos);
            processPixel(image);
            if (skipFlag) break;
        }
        if (skipFlag) break;
    }

    cursor_leftUp();
}

void puzzle_printImages(void) {
    for (int i = 0; i < pixelCount; i++) {
        printf("Pixel %d: scrambled(" BYTE_TO_BINARY_PATTERN "), original(" BYTE_TO_BINARY_PATTERN ")\n",
               i, BYTE_TO_BINARY(scrambledImage[0][i]), BYTE_TO_BINARY(originalImage[0][i]));
    }
}

// --- Permutations ---
static uint8_t applyPermutation(uint8_t byte, int perm[8]) {
    uint8_t result = 0;
    for (int i = 0; i < 8; ++i) {
        int bit = (byte >> perm[i]) & 1;
        result |= (bit << i);
    }
    return result;
}

static int nextPermutation(int *a, int n) {
    int i = n - 2;
    while (i >= 0 && a[i] > a[i + 1]) i--;
    if (i < 0) return 0;
    int j = n - 1;
    while (a[j] < a[i]) j--;
    int tmp = a[i]; a[i] = a[j]; a[j] = tmp;
    for (int k = i + 1, l = n - 1; k < l; k++, l--) {
        tmp = a[k]; a[k] = a[l]; a[l] = tmp;
    }
    return 1;
}

static int checkPermutation(int perm[8], int rowParity) {
    int count = (rowParity) ? oddPixelCount : evenPixelCount;
    for (int i = 0; i < count; i++) {
        if (originalImage[rowParity][i] != applyPermutation(scrambledImage[rowParity][i], perm))
            return 0;
    }
    return 1;
}

void puzzle_getPermutation(int perm[8], int rowParity) {
    do {
        if (checkPermutation(perm, rowParity)) {
            printf("Found matching permutation for rowParity=%d\n", rowParity);
            break;
        }
    } while (nextPermutation(perm, 8));
}

void puzzle_printPermutations(int permEven[8], int permOdd[8]) {
    for (int rowParity = 0; rowParity < 2; rowParity++) {
        int *perm = (rowParity) ? permOdd : permEven;
        printf("Pixel chiffre (%s): ", rowParity ? "odd" : "even");
        for (int i = 7; i >= 0; i--) printf("%d ", perm[i] + 1);
        printf("\nResultat      : ");
        for (int i = 7; i >= 0; i--) printf("%d ", i + 1);
        printf("\n\n");
    }
}

// --- Puzzle start ---
void puzzle_start(HInputs *inputsHandle, POINT positions[18]) {
    printf("\nSOLVING THE PUZZLE\n\n");
    Sleep(500);

    gInputs = inputsHandle;
    gInputs->customFunction = customFunction;

    ImageAnalyser image = {0};
    memcpy(image.bitsPositions, &positions[2], 16 * sizeof(POINT));
    image.imageStart = positions[0];
    image.imageEnd   = positions[1];

    checkImageBounds(&image);
    puzzle_analyseImage(&image);

    int permEven[8] = {0,1,2,3,4,5,6,7};
    int permOdd[8]  = {0,1,2,3,4,5,6,7};

    puzzle_getPermutation(permEven, 0);
    puzzle_getPermutation(permOdd, 1);

    puzzle_printPermutations(permEven, permOdd);
}
