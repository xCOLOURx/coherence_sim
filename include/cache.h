#pragma once
#include <cstdint>
#include <vector>
#include <list>
#include "bus.h"

struct CacheLine {
    bool valid = false;
    bool dirty = false;
    uint32_t tag = 0;
};

class Cache {
public:
    Cache(int size, int associativity, int block_size);
    ~Cache();

    bool access(uint32_t address, char op_type, Bus* bus);
    void tick(Bus* bus);
    bool is_access_done() const;

    uint64_t get_dirty_evictions() const;
    uint64_t get_cache_hits() const;
    uint64_t get_cache_misses() const;

    bool was_last_eviction_dirty() const;

private:
    int cache_size;
    int associativity;
    int block_size;
    int num_sets;
    int num_offset_bits;
    int num_index_bits;

    std::vector<std::vector<CacheLine>> sets;
    std::vector<std::list<int>> lru_queues;

    uint64_t cache_hits = 0;
    uint64_t cache_misses = 0;
    uint64_t dirty_evictions = 0;

    bool waiting_on_bus = false;
    uint32_t pending_index = 0;
    int pending_way = 0;
    uint32_t pending_tag = 0;
    char pending_op = 'r';

    bool last_eviction_dirty = false;
};
