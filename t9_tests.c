/*
 * You will want to replace this file with your test suite from HW5!
 */

#include <string.h>
#include "t9_lib.h"
#include "safe_assert.h"

int StringsEqual(const char* s1, const char* s2) {
    if (s1 == NULL || s2 == NULL) return s1 == s2;
    return strcmp(s1, s2) == 0;
}

suite("T9") {
    test("InitializeEmptyT9 returns an initialized struct") {
        T9* root = InitializeEmptyT9();
        
        safe_assert(root != NULL);
        safe_assert(PredictT9(root, "22") == NULL);
        
        DestroyT9(root);
    }

    test("AddWordToT9 successfully adds a single word") {
        T9* root = InitializeEmptyT9();
        AddWordToT9(root, "apple");
        
        // 'a' = 2, 'p' = 7, 'p' = 7, 'l' = 5, 'e' = 3
        char* result = PredictT9(root, "27753");
        
        safe_assert(StringsEqual(result, "apple"));
        
        DestroyT9(root);
    }

    test("PredictT9 handles collisions using the pound sign") {
        T9* root = InitializeEmptyT9();
        
        // Both 'book' and 'cool' map to 2665
        AddWordToT9(root, "book");
        AddWordToT9(root, "cool");
        
        char* result1 = PredictT9(root, "2665");
        char* result2 = PredictT9(root, "2665#");
        
        safe_assert(StringsEqual(result1, "book"));
        safe_assert(StringsEqual(result2, "cool"));
        
        DestroyT9(root);
    }
}