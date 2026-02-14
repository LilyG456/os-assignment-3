#ifndef LS2_H_INCLUDED
#define LS2_H_INCLUDED

#include "stack.h"

// function declarations, globals, constants here
#define TRUE 1
#define FALSE 0
#define INDENT "    "

void explore_directory(const char *path, int depth);
int search_directory(const char *path, const char *pattern, int depth, stack_t *s);
void printIndent(int depth);
void printdirectorystack(stack_t *s);

extern stack_t *s;  // pointer to the stack to hold the listings

#endif
