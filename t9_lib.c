// t9_lib.c
// Author: Jason Lee
// Date: May 19
// Description: Implementation of a T9 predictive text trie data structure.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "t9_lib.h"

#define MAX_WORD_LEN 50

typedef struct T9 {
    char* word;
    struct T9* children[11];
} T9;

int CharToDigit(char c);

// Converts a character to its corresponding T9 keypad digit index.
int CharToDigit(char c) {
    if (c == 'a' || c == 'b' || c == 'c') return 2;
    if (c == 'd' || c == 'e' || c == 'f') return 3;
    if (c == 'g' || c == 'h' || c == 'i') return 4;
    if (c == 'j' || c == 'k' || c == 'l') return 5;
    if (c == 'm' || c == 'n' || c == 'o') return 6;
    if (c == 'p' || c == 'q' || c == 'r' || c == 's') return 7;
    if (c == 't' || c == 'u' || c == 'v') return 8;
    if (c == 'w' || c == 'x' || c == 'y' || c == 'z') return 9;
    return -1;
}

// Allocates memory for a new T9 trie node and initializes it to empty.
T9* InitializeEmptyT9() {
    T9* root = (T9*)calloc(1, sizeof(T9));

    if (root == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for T9 node.\n");
        exit(EXIT_FAILURE);
    }
    return root;
}

// Traverses the trie to add a word, resolving collisions using the # path.
void AddWordToT9(T9* dict, const char* word) {
    if (dict == NULL || word == NULL || word[0] == '\0') return;

    T9* curr = dict;

    for (int i = 0; word[i] != '\0'; i++) {
        int index = CharToDigit(word[i]);

        if (index == -1) continue;

        if (curr->children[index] == NULL) {
            curr->children[index] = InitializeEmptyT9();
        }
        curr = curr->children[index];
    }

    while (curr->word != NULL) {
        if (strcmp(curr->word, word) == 0) {
            return;
        }
        if (curr->children[10] == NULL) {
            curr->children[10] = InitializeEmptyT9();
        }
        curr = curr->children[10];
    }

    size_t len = strlen(word) + 1;
    curr->word = (char*)malloc(len);

    if (curr->word != NULL) {
        strncpy(curr->word, word, len);
    } else {
        fprintf(stderr, "Error: Memory allocation failed for word string.\n");
        exit(EXIT_FAILURE);
    }
}

// Creates a T9 trie and populates it with words read from the specified file.
T9* InitializeFromFileT9(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return NULL;
    }

    T9* dict = InitializeEmptyT9();

    char buffer[MAX_WORD_LEN + 2];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        if (strlen(buffer) > 0) {
            AddWordToT9(dict, buffer);
        }
    }

    fclose(file);
    return dict;
}

// Searches the trie using the numeric input and returns the matching word.
char* PredictT9(T9* dict, const char* nums) {
    if (dict == NULL || nums == NULL) return NULL;

    T9* curr = dict;

    for (int i = 0; nums[i] != '\0'; i++) {
        int index = -1;

        if (nums[i] == '#') {
            index = 10;
        } else if (nums[i] >= '2' && nums[i] <= '9') {
            index = nums[i] - '0';
        } else {
            return NULL;
        }

        if (curr->children[index] == NULL) {
            return NULL;
        }

        curr = curr->children[index];
    }

    return curr->word;
}

// Recursively frees all memory associated with the trie nodes and stored words.
void DestroyT9(T9* dict) {
    if (dict == NULL) return;

    for (int i = 0; i < 11; i++) {
        if (dict->children[i] != NULL) {
            DestroyT9(dict->children[i]);
        }
    }

    if (dict->word != NULL) {
        free(dict->word);
    }

    free(dict);
}
