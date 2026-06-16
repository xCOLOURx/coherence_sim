#include "cpu.h"
#include <iostream>

const int L1_HIT_LATENCY = 1;

CPU::CPU(int cache_size, int associativity, int block_size, Bus* bus) {
    l1_cache = std::make_unique<Cache>(cache_size, associativity, block_size);
    this->bus = bus;
}

CPU::~CPU() {
    if (trace_file.is_open()) {
        trace_file.close();
    }
}

void CPU::load_trace(const std::string& trace_path) {
    trace_file.open(trace_path);
    if (!trace_file.is_open()) {
        std::cerr << "Error: Could not open trace file " << trace_path << std::endl;
        finished = true;
    }
}

bool CPU::is_finished() const {
    return finished;
}

void CPU::run_cycle() {
    if (finished) return;

    cycle_count++;

    l1_cache->tick(bus);

    if (waiting_on_cache) {
        if (l1_cache->is_access_done()) {
            waiting_on_cache = false; 
        } else {
            return; 
        }
    }

    if (cycles_remaining > 0) {
        cycles_remaining--;
        return;
    }

    int type;
    uint32_t value;
    if (!(trace_file >> type >> std::hex >> value)) {
        finished = true;
        return;
    }

    if (type == 0) {
        // Load
        load_instructions++;
        bool was_miss = l1_cache->access(value, 'r', bus);

        if (!l1_cache->is_access_done()) {
            waiting_on_cache = true;
        }

        if (was_miss) {
            idle_cycles += 1;  // tag lookup
            idle_cycles += 100; // read_block
            if (l1_cache->was_last_eviction_dirty()) {
                idle_cycles += 100; // writeback penalty
            }
        } else {
            idle_cycles += 1; // cache hit
        }
    }
    else if (type == 1) {
        // Store
        store_instructions++;
        bool was_miss = l1_cache->access(value, 'w', bus);

        if (!l1_cache->is_access_done()) {
            waiting_on_cache = true;
        }

        if (was_miss) {
            idle_cycles += 1;
            idle_cycles += 100;
            if (l1_cache->was_last_eviction_dirty()) {
                idle_cycles += 100;
            }
        } else {
            idle_cycles += 1;
        }
    } else {
        compute_cycles += value;
        if (value > 0) {
            cycles_remaining = value - 1;
        }
    }
}


// Getter
uint64_t CPU::get_cycle_count() const { return cycle_count; }
uint64_t CPU::get_compute_cycles() const { return compute_cycles; }
uint64_t CPU::get_cache_hits() const { return l1_cache->get_cache_hits(); }
uint64_t CPU::get_cache_misses() const { return l1_cache->get_cache_misses(); }
uint64_t CPU::get_load_count() const { return load_instructions; }
uint64_t CPU::get_store_count() const { return store_instructions; }
uint64_t CPU::get_idle_cycles() const { return idle_cycles; }

uint64_t CPU::get_dirty_evictions() const { return l1_cache->get_dirty_evictions(); }

