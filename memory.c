#include <stdio.h>
#include <limits.h>

#define MAPMAX 100

struct MEMORY_BLOCK {
    int start_address;
    int end_address;
    int segment_size;
    int process_id; // 0 indicates a free block
};

struct MEMORY_BLOCK NULLBLOCK = {0, 0, 0, 0};

// Best Fit Allocation
struct MEMORY_BLOCK best_fit_allocate(int request_size, struct MEMORY_BLOCK memory_map[MAPMAX], 
                                     int *map_cnt, int process_id) {
    
    int best_index = -1;
    int best_size = INT_MAX;
    
    // Find the best fit free block
    for (int i = 0; i < *map_cnt; i++) {
        if (memory_map[i].process_id == 0 && memory_map[i].segment_size >= request_size) {
            if (memory_map[i].segment_size < best_size) {
                best_size = memory_map[i].segment_size;
                best_index = i;
            }
        }
    }
    
    // No suitable block found
    if (best_index == -1) {
        return NULLBLOCK;
    }
    
    struct MEMORY_BLOCK *block = &memory_map[best_index];
    
    // If block is exactly the right size
    if (block->segment_size == request_size) {
        block->process_id = process_id;
        return *block;
    }
    
    // If block is larger, split it
    struct MEMORY_BLOCK allocated_block = {
        .start_address = block->start_address,
        .end_address = block->start_address + request_size - 1,
        .segment_size = request_size,
        .process_id = process_id
    };
    
    // Update the original block to become the remaining free space
    block->start_address = allocated_block.end_address + 1;
    block->segment_size = block->end_address - block->start_address + 1;
    
    // Insert the allocated block at the current position
    for (int i = *map_cnt; i > best_index; i--) {
        memory_map[i] = memory_map[i - 1];
    }
    memory_map[best_index] = allocated_block;
    (*map_cnt)++;
    
    return allocated_block;
}

// First Fit Allocation
struct MEMORY_BLOCK first_fit_allocate(int request_size, struct MEMORY_BLOCK memory_map[MAPMAX], 
                                      int *map_cnt, int process_id) {
    
    // Find the first fit free block
    for (int i = 0; i < *map_cnt; i++) {
        if (memory_map[i].process_id == 0 && memory_map[i].segment_size >= request_size) {
            struct MEMORY_BLOCK *block = &memory_map[i];
            
            // If block is exactly the right size
            if (block->segment_size == request_size) {
                block->process_id = process_id;
                return *block;
            }
            
            // If block is larger, split it
            struct MEMORY_BLOCK allocated_block = {
                .start_address = block->start_address,
                .end_address = block->start_address + request_size - 1,
                .segment_size = request_size,
                .process_id = process_id
            };
            
            // Update the original block to become the remaining free space
            block->start_address = allocated_block.end_address + 1;
            block->segment_size = block->end_address - block->start_address + 1;
            
            // Insert the allocated block at the current position
            for (int j = *map_cnt; j > i; j--) {
                memory_map[j] = memory_map[j - 1];
            }
            memory_map[i] = allocated_block;
            (*map_cnt)++;
            
            return allocated_block;
        }
    }
    
    return NULLBLOCK;
}

// Worst Fit Allocation
struct MEMORY_BLOCK worst_fit_allocate(int request_size, struct MEMORY_BLOCK memory_map[MAPMAX], 
                                      int *map_cnt, int process_id) {
    
    int worst_index = -1;
    int worst_size = -1;
    
    // Find the worst fit free block (largest block)
    for (int i = 0; i < *map_cnt; i++) {
        if (memory_map[i].process_id == 0 && memory_map[i].segment_size >= request_size) {
            if (memory_map[i].segment_size > worst_size) {
                worst_size = memory_map[i].segment_size;
                worst_index = i;
            }
        }
    }
    
    // No suitable block found
    if (worst_index == -1) {
        return NULLBLOCK;
    }
    
    struct MEMORY_BLOCK *block = &memory_map[worst_index];
    
    // If block is exactly the right size
    if (block->segment_size == request_size) {
        block->process_id = process_id;
        return *block;
    }
    
    // If block is larger, split it
    struct MEMORY_BLOCK allocated_block = {
        .start_address = block->start_address,
        .end_address = block->start_address + request_size - 1,
        .segment_size = request_size,
        .process_id = process_id
    };
    
    // Update the original block to become the remaining free space
    block->start_address = allocated_block.end_address + 1;
    block->segment_size = block->end_address - block->start_address + 1;
    
    // Insert the allocated block at the current position
    for (int i = *map_cnt; i > worst_index; i--) {
        memory_map[i] = memory_map[i - 1];
    }
    memory_map[worst_index] = allocated_block;
    (*map_cnt)++;
    
    return allocated_block;
}

// Next Fit Allocation
struct MEMORY_BLOCK next_fit_allocate(int request_size, struct MEMORY_BLOCK memory_map[MAPMAX], 
                                     int *map_cnt, int process_id, int last_address) {
    
    int start_index = 0;
    
    // Find the index to start searching from
    for (int i = 0; i < *map_cnt; i++) {
        if (memory_map[i].start_address >= last_address) {
            start_index = i;
            break;
        }
    }
    
    // Search from start_index to end
    for (int count = 0; count < *map_cnt; count++) {
        int i = (start_index + count) % *map_cnt;
        
        if (memory_map[i].process_id == 0 && memory_map[i].segment_size >= request_size) {
            struct MEMORY_BLOCK *block = &memory_map[i];
            
            // If block is exactly the right size
            if (block->segment_size == request_size) {
                block->process_id = process_id;
                return *block;
            }
            
            // If block is larger, split it
            struct MEMORY_BLOCK allocated_block = {
                .start_address = block->start_address,
                .end_address = block->start_address + request_size - 1,
                .segment_size = request_size,
                .process_id = process_id
            };
            
            // Update the original block to become the remaining free space
            block->start_address = allocated_block.end_address + 1;
            block->segment_size = block->end_address - block->start_address + 1;
            
            // Insert the allocated block at the current position
            for (int j = *map_cnt; j > i; j--) {
                memory_map[j] = memory_map[j - 1];
            }
            memory_map[i] = allocated_block;
            (*map_cnt)++;
            
            return allocated_block;
        }
    }
    
    return NULLBLOCK;
}

// Release Memory and Merge Adjacent Free Blocks
void release_memory(struct MEMORY_BLOCK freed_block, struct MEMORY_BLOCK memory_map[MAPMAX], 
                   int *map_cnt) {
    
    // Find the block in memory_map and mark it as free
    int freed_index = -1;
    for (int i = 0; i < *map_cnt; i++) {
        if (memory_map[i].start_address == freed_block.start_address &&
            memory_map[i].end_address == freed_block.end_address &&
            memory_map[i].process_id == freed_block.process_id) {
            
            memory_map[i].process_id = 0; // Mark as free
            freed_index = i;
            break;
        }
    }
    
    if (freed_index == -1) {
        return; // Block not found
    }
    
    // Try to merge with previous block if free
    if (freed_index > 0) {
        struct MEMORY_BLOCK *prev = &memory_map[freed_index - 1];
        struct MEMORY_BLOCK *current = &memory_map[freed_index];
        
        if (prev->process_id == 0 && prev->end_address + 1 == current->start_address) {
            // Merge current into previous
            prev->end_address = current->end_address;
            prev->segment_size = prev->end_address - prev->start_address + 1;
            
            // Remove current block
            for (int i = freed_index; i < *map_cnt - 1; i++) {
                memory_map[i] = memory_map[i + 1];
            }
            (*map_cnt)--;
            freed_index--; // Update index after merge
        }
    }
    
    // Try to merge with next block if free
    if (freed_index < *map_cnt - 1) {
        struct MEMORY_BLOCK *current = &memory_map[freed_index];
        struct MEMORY_BLOCK *next = &memory_map[freed_index + 1];
        
        if (next->process_id == 0 && current->end_address + 1 == next->start_address) {
            // Merge next into current
            current->end_address = next->end_address;
            current->segment_size = current->end_address - current->start_address + 1;
            
            // Remove next block
            for (int i = freed_index + 1; i < *map_cnt - 1; i++) {
                memory_map[i] = memory_map[i + 1];
            }
            (*map_cnt)--;
        }
    }
}