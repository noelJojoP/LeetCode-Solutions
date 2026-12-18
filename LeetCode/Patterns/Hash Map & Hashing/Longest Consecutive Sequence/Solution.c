// Comparator function required by qsort to sort integers in ascending order
int compare(const void* a, const void* b) {
    int int_a = *(const int*)a;
    int int_b = *(const int*)b;
    if (int_a < int_b) return -1;
    if (int_a > int_b) return 1;
    return 0;
}

int longestConsecutive(int* nums, int numsSize) {
    // 1. Handle empty array edge case
    if (numsSize == 0) {
        return 0;
    }

    // 2. Sort the array in ascending order
    qsort(nums, numsSize, sizeof(int), compare);

    int longest = 1;
    int currentStreak = 1;

    // 3. Scan the sorted array to count consecutive elements
    for (int i = 1; i < numsSize; i++) {
        // Skip duplicate numbers (they don't extend or break the streak)
        if (nums[i] == nums[i - 1]) {
            continue;
        }
        
        // If current number is exactly 1 greater than the previous, extend the streak
        if (nums[i] == nums[i - 1] + 1) {
            currentStreak++;
        } else {
            // Streak is broken; save the best streak so far and reset
            if (currentStreak > longest) {
                longest = currentStreak;
            }
            currentStreak = 1;
        }
    }

    // 4. Final check in case the longest streak ended at the last element
    if (currentStreak > longest) {
        longest = currentStreak;
    }

    return longest;
}