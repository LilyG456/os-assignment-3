#include <stdlib.h>
#include <stdio.h>
#include "stack.h"
#include "ls2.h"

/**
 * Main function
 * Usage: ls2 <path> [exact-match-pattern]
 */
int main(int argc, char* argv[]) {
	if (argc < 2 || argc > 3) {
        fprintf(stderr, "Incorrect number of arguments: %s <path> [exact-match-pattern]\n", argv[0]);
        return 1;
    }

    const char *path = argv[1];
    if(argc == 2) {
        printf("Mode 1: List all files and directories in %s\n", path);
    } else {
        printf("Mode 2: Search for files matching '%s' in %s\n", argv[2], path);
    }

    if (argc == 3) {
        // Mode 2: File Search
        stack_t *s = initstack(); // Initialize the stack
        search_directory(argv[1], argv[2], 1, s); 
        printdirectorystack(s); // Print the stack contents
        freestack(s); // Free the stack memory
    } else {
        // Mode 1: List all files and directories
        explore_directory(argv[1], 0);
    }
    return 0;
}
