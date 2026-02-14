#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "ls2.h"

// TODO: function definitions here for ls2

void explore_directory(const char *path, int depth){
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("Failed to open directory");
        return;
    }
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue; // Need to skip current and parent directory entries to avoid infinite recursion
        }

        int len = strlen(path) + strlen(entry->d_name) + 2;
        char *full_path = malloc(len);
        snprintf(full_path, len, "%s/%s", path, entry->d_name);

        struct stat file_stat;
        if (stat(full_path, &file_stat) == -1) { // Get file status to determine if it's a directory or a regular file
            perror("Failed to get file status");
            free(full_path);
            continue;
        }

        if (S_ISDIR(file_stat.st_mode)) { // Check if it's a directory
            printIndent(depth);
            printf("%s/ (directory)\n", entry->d_name);
            explore_directory(full_path, depth + 1); // Recurses for each subdirectory
        } else if (S_ISREG(file_stat.st_mode)) { // Check if it's a regular file
            printIndent(depth);
            printf("%s (%ld bytes)\n", entry->d_name, file_stat.st_size);
        }
        free(full_path);
    }
    closedir(dir);
}

int search_directory(const char *path, const char *pattern, int depth, stack_t *s) {
    int found = 0; // This variable shows if we found a match in the current directory
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("Failed to open directory");
        return 0;

    }
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue; // Skip current and parent directory entries
        }

        int len = strlen(path) + strlen(entry->d_name) + 2;
        char *full_path = malloc(len);
        snprintf(full_path, len, "%s/%s", path, entry->d_name);

        struct stat file_stat;
        if (stat(full_path, &file_stat) == -1) { // Get file status
            perror("Failed to get file status");
            free(full_path);
            continue;
        }

        if (S_ISDIR(file_stat.st_mode)) { // Checks if it's a directory
            int sub_found = search_directory(full_path, pattern, depth + 1, s);

            if (sub_found) {
                push(s, full_path); // Push the directory path onto the stack if a match was found in this directory or a subdirectory
                found = 1;
            }
        } else if (S_ISREG(file_stat.st_mode)) { // Check if it's a regular file
            if (strcmp(entry->d_name, pattern) == 0) { // Check if the file name matches the pattern
                push(s, full_path); // Push the file path onto the stack if it matches the pattern
                found = 1; // Set found to true if we find a match in the directory
            }
        }

        free(full_path);
    }
    closedir(dir);
    return found; // Return whether a match was found in this directory or a subdirectory
}

void printdirectorystack(stack_t *s) {
    stacknode_t *current = s->top;
    while (current != NULL) {
        char *path = current->data;

        struct stat st;
        if (stat(path, &st) == -1) {
            current = current->next;
            continue;
        }

        // Counting the slashes to determine the depth
        int depth = 0;
        for (int i = 0; path[i]; i++) {
            if (path[i] == '/'){
                depth++;
            }
        }

        // Printing the indentation
        for (int i = 0; i < depth; i++)
            printf("    ");

        if (S_ISDIR(st.st_mode)) {
            printf("%s/ (directory)\n", strrchr(path, '/') + 1);
        } else {
            printf("%s (%ld bytes)\n", strrchr(path, '/') + 1, st.st_size);
        }

        current = current->next;
    }
}

void printIndent(int depth) {
    for (int i = 0; i < depth; i++) {
        printf(INDENT);
    }
}


