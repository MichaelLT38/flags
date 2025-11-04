#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Optimal flag definitions using binary literals
/*Example: The following four flags
could represent elemental damage multipliers in a game:
Lower 4 bits (0-3): Element flags
Upper 4 bits (4-7): Count of active elements

Flag 0x1: Earth damage
Flag 0x2: Air damage
Flag 0x4: Fire damage
Flag 0x8: Water damage
*/

#define EARTH 0b0001 // Earth damage
#define AIR 0b0010 // Air damage
#define FIRE 0b0100 // Fire damage
#define WATER 0b1000 // Water damage

// Masks for extracting different parts of the packed integer
#define ELEMENT_MASK 0b00001111 // Mask for element flags (lower 4 bits)
#define COUNT_MASK 0b11110000   // Mask for count (upper 4 bits)
#define COUNT_SHIFT 4           // Bit shift for count storage



// Count bits in the element flags (lower 4 bits only)
short CountElementBits(unsigned int n) {
    short count = 0;
    n &= ELEMENT_MASK; // Only count bits in element flags
    while (n) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}

// Update the count in the packed integer
unsigned int UpdateElementCount(unsigned int packedData) {
    unsigned int elements = packedData & ELEMENT_MASK;
    unsigned int count = CountElementBits(elements);
    return elements | (count << COUNT_SHIFT);
}

// Extract element flags from packed data
unsigned int GetElements(unsigned int packedData) {
    return packedData & ELEMENT_MASK;
}

// Extract count from packed data
unsigned int GetCount(unsigned int packedData) {
    return (packedData & COUNT_MASK) >> COUNT_SHIFT;
}

// Parse element string and return corresponding flag value
unsigned int ParseElement(const char* element) {
    if (strcmp(element, "earth") == 0 || strcmp(element, "EARTH") == 0) {
        return EARTH;
    } else if (strcmp(element, "air") == 0 || strcmp(element, "AIR") == 0) {
        return AIR;
    } else if (strcmp(element, "fire") == 0 || strcmp(element, "FIRE") == 0) {
        return FIRE;
    } else if (strcmp(element, "water") == 0 || strcmp(element, "WATER") == 0) {
        return WATER;
    }
    return 0; // Invalid element
}

// Display usage instructions
void PrintUsage(const char* programName) {
    printf("Usage: %s [elements...]\n", programName);
    printf("Elements: earth, air, fire, water (case insensitive)\n");
    printf("Examples:\n");
    printf("  %s earth fire water\n", programName);
    printf("  %s AIR WATER\n", programName);
    printf("  %s (no arguments - no elements set)\n", programName);
}

int main(int argc, char *argv[]) {
    unsigned int PackedElements = 0;

    // Check if help is requested
    if (argc > 1 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) {
        PrintUsage(argv[0]);
        return 0;
    }

    // Process command-line arguments
    printf("Processing command-line arguments:\n");
    for (int i = 1; i < argc; i++) {
        unsigned int elementFlag = ParseElement(argv[i]);
        if (elementFlag != 0) {
            PackedElements |= elementFlag;
            printf("  Added: %s\n", argv[i]);
        } else {
            printf("  Warning: Unknown element '%s' ignored\n", argv[i]);
        }
    }

    // Update the count after processing all arguments
    PackedElements = UpdateElementCount(PackedElements);

    if (argc == 1) {
        printf("No elements specified.\n");
        PrintUsage(argv[0]);
    }

    printf("Packed value: 0x%02X\n", PackedElements);
    printf("Number of active elemental damage types: %u\n", GetCount(PackedElements));

    // Check which flags are set using the packed data
    unsigned int currentElements = GetElements(PackedElements);
    
    if (currentElements != 0) { 
        if ((currentElements & EARTH) != 0) {
            printf("Earth damage is set.\n");
        } else {
            printf("Earth damage is not set.\n");
        }

        if((currentElements & AIR) != 0) {
            printf("Air damage is set.\n");
        } else {
            printf("Air damage is not set.\n");
        }

        if((currentElements & FIRE) != 0) {
            printf("Fire damage is set.\n");
        } else {
            printf("Fire damage is not set.\n");
        }

        if((currentElements & WATER) != 0) {
            printf("Water damage is set.\n");
        } else {
            printf("Water damage is not set.\n");
        }
    }else {
        printf("No elemental damage types are set.\n");
    }
    
    return 0;
}