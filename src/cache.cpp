#include "cache.h"
#include <iostream>


const int L1_HIT_LATENCY = 1;

Cache::Cache(int size, int associativity, int block_size)
    : cache_size(size), associativity(associativity), block_size(block_size) {
    num_sets = size / (associativity * block_size);
    num_offset_bits = __builtin_ctz(block_size);
    num_index_bits = __builtin_ctz(num_sets);
    sets.resize(num_sets, std::vector<CacheLine>(associativity));
    lru_queues.resize(num_sets);
    for (int i = 0; i < num_sets; ++i) {
        for (int j = 0; j < associativity; ++j) {
            lru_queues[i].push_back(j);
        }
    }
}

Cache::~Cache() {}

bool Cache::access(uint32_t address, char op_type, Bus* bus) {
    last_eviction_dirty = false; 

    uint32_t temp_address = address >> num_offset_bits;
    uint32_t index_mask = (1 << num_index_bits) - 1;
    uint32_t index = temp_address & index_mask;
    uint32_t tag = temp_address >> num_index_bits;

    // HIT
    for (int i = 0; i < associativity; ++i) {
        if (sets[index][i].valid && sets[index][i].tag == tag) {
            cache_hits++;
            lru_queues[index].remove(i);
            lru_queues[index].push_front(i);
            if (op_type == 'w') {
                sets[index][i].dirty = true;
            }
            return false;
        }
    }

    // MISS
    cache_misses++;
    int victim_way = lru_queues[index].back();

    // DEBUG PRINT: log misses and victims

    uint32_t victim_tag = sets[index][victim_way].tag;
    printf("cycle %llu: miss addr=%08x victim tag=%08x index=%u\n",
        bus->get_current_cycle(),  // optional; or use 0 if bus has no cycle counter
        address, victim_tag, index);
    

    if (sets[index][victim_way].valid && sets[index][victim_way].dirty) {
        dirty_evictions++;
        bus->add_request(BusRequestType::WRITE_BACK);
        last_eviction_dirty = true;
    }

    bus->add_request(BusRequestType::READ_BLOCK);

    pending_index = index;
    pending_way = victim_way;
    pending_tag = tag;
    pending_op = op_type;
    waiting_on_bus = true;

    return true; 
}

void Cache::tick(Bus* bus) {
    if (!waiting_on_bus) return;

    if (!bus->is_busy()) {
        sets[pending_index][pending_way].valid = true;
        sets[pending_index][pending_way].tag = pending_tag;
        sets[pending_index][pending_way].dirty = (pending_op == 'w');

        lru_queues[pending_index].remove(pending_way);
        lru_queues[pending_index].push_front(pending_way);

        waiting_on_bus = false;
    }
}

bool Cache::is_access_done() const {
    return !waiting_on_bus;
}

uint64_t Cache::get_dirty_evictions() const { return dirty_evictions; }
uint64_t Cache::get_cache_hits() const { return cache_hits; }
uint64_t Cache::get_cache_misses() const { return cache_misses; }


bool Cache::was_last_eviction_dirty() const { return last_eviction_dirty; }
