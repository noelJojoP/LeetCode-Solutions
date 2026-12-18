typedef struct {
    int key;
    bool occupied;
} HashSlot;

static uint32_t hash_int(int key, uint32_t mask) {
    uint64_t x = (uint64_t)(uint32_t)key;
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;
    return (uint32_t)(x & (uint64_t)mask);
}

static void insert_key(HashSlot* table, uint32_t mask, int key) {
    uint32_t idx = hash_int(key, mask);
    while (table[idx].occupied) {
        if (table[idx].key == key) {
            return;
        }
        idx = (idx + 1U) & mask;
    }
    table[idx].key = key;
    table[idx].occupied = true;
}

static bool contains_key(const HashSlot* table, uint32_t mask, int key) {
    uint32_t idx = hash_int(key, mask);
    while (table[idx].occupied) {
        if (table[idx].key == key) {
            return true;
        }
        idx = (idx + 1U) & mask;
    }
    return false;
}

int longestConsecutive(int* nums, int numsSize) {
    if (numsSize <= 0) {
        return 0;
    }

    /* Power-of-two capacity >= 4 * numsSize keeps load factor <= 0.25 */
    uint32_t capacity = 16U;
    uint32_t target = (uint32_t)numsSize * 4U;
    while (capacity < target) {
        capacity <<= 1;
    }
    uint32_t mask = capacity - 1U;

    HashSlot* table = (HashSlot*)calloc(capacity, sizeof(HashSlot));
    if (!table) {
        return 0;
    }

    for (int i = 0; i < numsSize; i++) {
        insert_key(table, mask, nums[i]);
    }

    int best = 0;

    for (uint32_t i = 0; i < capacity; i++) {
        if (!table[i].occupied) {
            continue;
        }

        int current = table[i].key;

        /* Only start counting if 'current' is the beginning of a sequence */
        if (current != INT_MIN && contains_key(table, mask, current - 1)) {
            continue;
        }

        int length = 1;
        while (current != INT_MAX && contains_key(table, mask, current + 1)) {
            current += 1;
            length += 1;
        }

        if (length > best) {
            best = length;
        }
    }

    free(table);
    return best;
}