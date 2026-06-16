#pragma once
#include <cstdint>
#include <fstream>
#include <memory>
#include "cache.h"
#include "bus.h"

class CPU {
public:
    CPU(int cache_size, int associativity, int block_size, Bus* bus);
    ~CPU();

    void load_trace(const std::string& trace_path);
    bool is_finished() const;
    void run_cycle();

    uint64_t get_cycle_count() const;
    uint64_t get_compute_cycles() const;
    uint64_t get_cache_hits() const;
    uint64_t get_cache_misses() const;
    uint64_t get_load_count() const;
    uint64_t get_store_count() const;
    uint64_t get_idle_cycles() const;
    uint64_t get_dirty_evictions() const;


private:
    std::unique_ptr<Cache> l1_cache;
    Bus* bus;
    std::ifstream trace_file;

    uint64_t cycle_count = 0;
    uint64_t compute_cycles = 0;
    uint64_t load_instructions = 0;
    uint64_t store_instructions = 0;
    uint64_t cycles_remaining = 0;

    bool finished = false;
    bool waiting_on_cache = false;

    uint64_t idle_cycles = 0;
};
