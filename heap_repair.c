#include "funcs.h"

static
struct __attribute__((packed)) {
    uint32_t free_bytes;

    uint32_t chunk_cnt;
    struct {
        void *base;
        void *end;
    } chunks[4];

    void *free_list[32];
} *heap_meta = (void *)HEAP_METADATA;

const
uint32_t chunks[] = HEAP_CHUNKS;

static const
size_t chunks_cnt = sizeof(chunks) / sizeof(*chunks);

static
void process_chunk(void *base) {
    uint32_t total_size = 0;
    uint32_t free_size = 0;

    void *block = base;

    /* iterate heap blocks for a given chunk */
    int idx = 0;
    while (1) {
        /* extracting metadata */
        uint32_t prev = *(uint32_t *)block;
        uint32_t cur  = *((uint32_t *)block + 1);
        bool this_free = (prev & 1) != 0;
        bool prev_free = (prev & 2) != 0;

        uint32_t size = cur << HEAP_BLOCKSIZE_SHIFT;

        /* N94AP 5.0.1 has a zero-sized terminator inside chunk 0. */
        if (cur == 0 || size == 0) break;
        if (idx >= 64) break;

        total_size += size;

        if (this_free) {
            free_size += size;

            void *bkd = *(void **)(block + (1 << HEAP_BLOCKSIZE_SHIFT) + 4);

            /* if free_list.bkd points inside of free_list heads array, update it accordingly */
            if (bkd >= (void *)&heap_meta->free_list && bkd < (void *)(heap_meta + 1)) {
                *(void **)bkd = block;
            }
        }

        /* should be a good enough marker to stop iterating */
        if (cur == 1 && idx != 0) {
            break;
        }

        block += size;
        idx++;
    }

    /* update the chunk array */
    heap_meta->chunks[heap_meta->chunk_cnt].base = base;
    heap_meta->chunks[heap_meta->chunk_cnt].end = base + total_size;
    heap_meta->chunk_cnt++;

    /* update the free bytes counter */
    heap_meta->free_bytes += free_size;

    // printf("processed chunk @ %p, total size: 0x%x\n", base, total_size);
}

void heap_repair(void) {
    // printf("repairing heap metadata\n");

    /* clear out corrupted heap metadata */
    memset(heap_meta, 0, sizeof(*heap_meta));

    /* iterating chunks and fixing the metadata accordingly */
    for (int i = 0; i < chunks_cnt; i++) {
        process_chunk((void *)chunks[i]);
    }
}
