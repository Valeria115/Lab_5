#include "../include/BlockMemory.hpp"
#include <cstddef>
#include <new>

BlockMemory::BlockMemory(std::size_t totalSize, std::size_t blockSize) 
    : total_size(totalSize), used_size(0), block_size(blockSize), free_blocks() 
{
    base_ptr = new char[total_size];
}


BlockMemory::~BlockMemory() {
    delete[] base_ptr;
    free_blocks.clear();
}

void* BlockMemory::do_allocate(std::size_t bytes, std::size_t alignment) {
    
    if (!free_blocks.empty()) {
        void* ptr = free_blocks.front();
        free_blocks.pop_front();
        return ptr;
    }

    std::size_t offset = ((used_size + alignment - 1) / alignment) * alignment;

    if (offset + bytes > total_size) {
        throw std::bad_alloc();
    }
    
    void* ptr = base_ptr + offset;
    used_size = offset + bytes;
    return ptr;
}

void BlockMemory::do_deallocate(void *p, std::size_t bytes, std::size_t alignment) {
    free_blocks.push_back(p);
}

bool BlockMemory::do_is_equal(const std::pmr::memory_resource &other) const noexcept{
    return this == &other;
}