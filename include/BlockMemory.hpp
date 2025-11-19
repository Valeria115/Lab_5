#pragma once

#include <memory_resource>
#include <list>
#include <cstddef>

class BlockMemory : public std::pmr::memory_resource {
private:
    char* base_ptr;
    std::size_t total_size;
    std::size_t used_size;
    std::size_t block_size;
    std::list<void*> free_blocks;

public:
    BlockMemory(std::size_t totalSize, std::size_t blockSize);
    ~BlockMemory();

    BlockMemory(const BlockMemory&) = delete;
    BlockMemory& operator=(const BlockMemory&) = delete;

protected:
    void * do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void *p, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource &other) const noexcept override;

};
