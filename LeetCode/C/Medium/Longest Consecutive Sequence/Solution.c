typedef struct {
    int key;
    bool occupied;
} HashSlot;

/* Simple hash function that handles negative numbers safely */
static unsigned int hash_int(int key, unsigned int capacity) {
    unsigned int u = (unsigned int)key;
    u ^= u >> 16;
    u *= 0x7feb352dU;
    u ^= u >> 15;
    u *= 0x846ca68bU;
    u ^= u >> 16;
    return u & (capacity - 1);
}

static void insert_key(HashSlot* table, unsigned int capacity, int key) {
    unsigned int idx = hash_int(key, capacity);
    while (table[idx].occupied) {
        if (table[idx].key == key) {
            return; /* Already present (skip duplicate) */
        }
        idx = (idx + 1) & (capacity - 1);
    }
    table[idx].key = key;
    table[idx].occupied = true;
}

static bool contains_key(const HashSlot* table, unsigned int capacity, int key) {
    unsigned int idx = hash_int(key, capacity);
    while (table[idx].occupied) {
        if (table[idx].key == key) {
            return true;
        }
        idx = (idx + 1) & (capacity - 1);
    }
    return false;
}

int longestConsecutive(int* nums, int numsSize) {
    if (numsSize <= 0) {
        return 0;
    }

    /* Choose a power-of-two capacity at least 2x numsSize to keep load low */
    unsigned int capacity = 16;
    while (capacity < (unsigned int)numsSize * 2U) {
        capacity <<= 1;
    }

    HashSlot* table = (HashSlot*)calloc(capacity, sizeof(HashSlot));
    if (!table) {
        return 0;
    }

    /* Step 1: Put all numbers into the hash table */
    for (int i = 0; i < numsSize; i++) {
        insert_key(table, capacity, nums[i]);
    }

    int best = 0;

    /* Step 2: Only start counting from the beginning of a sequence */
    for (int i = 0; i < numsSize; i++) {
        int current = nums[i];

        /* If (current - 1) exists, 'current' is not the start of a sequence */
        if (current != INT_MIN && contains_key(table, capacity, current - 1)) {
            continue;
        }

        int length = 1;
        while (current != INT_MAX && contains_key(table, capacity, current + 1)) {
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