#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    if (argc == 1) {
        printf("Lumina Runtime\n");
        printf("Usage: \n");
        printf(" lum file.lb\n");
        return 1;
    }

    return 0;
}