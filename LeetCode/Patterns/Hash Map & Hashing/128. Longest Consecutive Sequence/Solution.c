#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

typedef struct {
    int *keys;
    bool *occupied;
    int capacity;
} HashSet;

HashSet* createSet(int size) {
    HashSet *set = (HashSet*)malloc(sizeof(HashSet));
    set->capacity = size * 2 + 1;
    set->keys = (int*)malloc(sizeof(int) * set->capacity);
    set->occupied = (bool*)calloc(set->capacity, sizeof(bool));
    return set;
}

unsigned int hash(int key, int capacity) {
    return ((unsigned int)key) % (unsigned int)capacity;
}

void insert(HashSet *set, int key) {
    unsigned int idx = hash(key, set->capacity);
    while (set->occupied[idx]) {
        if (set->keys[idx] == key) return;
        idx = (idx + 1) % (unsigned int)set->capacity;
    }
    set->keys[idx] = key;
    set->occupied[idx] = true;
}

bool contains(HashSet *set, long long key) {
    if (key < INT_MIN || key > INT_MAX) return false;
    int ikey = (int)key;
    unsigned int idx = hash(ikey, set->capacity);
    while (set->occupied[idx]) {
        if (set->keys[idx] == ikey) return true;
        idx = (idx + 1) % (unsigned int)set->capacity;
    }
    return false;
}

int longestConsecutive(int* nums, int numsSize) {
    if (numsSize == 0) return 0;
    HashSet *set = createSet(numsSize);
    for (int i = 0; i < numsSize; i++) insert(set, nums[i]);

    int longest = 0;
    for (int i = 0; i < set->capacity; i++) {
        if (!set->occupied[i]) continue;
        int num = set->keys[i];
        if (!contains(set, (long long)num - 1)) {
            long long curr = num;
            int streak = 1;
            while (contains(set, curr + 1)) {
                curr++;
                streak++;
            }
            if (streak > longest) longest = streak;
        }
    }
    free(set->keys);
    free(set->occupied);
    free(set);
    return longest;
}