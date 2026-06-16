#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include "cpu.h" 

int main(int argc, char* argv[]) {
    // Default parameters
    std::string protocol = "NONE";
    std::string benchmark_name = "blackscholes"; 
    int cache_size = 4 * 1024;      // 4 KB
    int associativity = 2;          // 2-way
    int block_size = 32;            // 32 bytes

    if (argc == 6) {
        protocol = argv[1];
        benchmark_name = argv[2];
        cache_size = std::stoi(argv[3]);
        associativity = std::stoi(argv[4]);
        block_size = std::stoi(argv[5]);
    } else if (argc != 1) {
        std::cerr << "Usage: " << argv[0]
                  << " <protocol> <input_file> <cache_size> <associativity> <block_size>"
                  << std::endl;
        return 1;
    }

    std::string trace_filename = "data/" + benchmark_name + "_0.data";

    auto bus = std::make_unique<Bus>(block_size);
    auto cpu = std::make_unique<CPU>(cache_size, associativity, block_size, bus.get());
    cpu->load_trace(trace_filename);

    while (!cpu->is_finished() || bus->is_busy()) {
        cpu->run_cycle();
        bus->tick();
    }

    std::cout << "--- CS4223 Cache Coherence Simulator ---" << std::endl;
    std::cout << "1. Overall Execution Cycle: " << cpu->get_cycle_count() - 1 << std::endl;
    std::cout << "2. Total Compute Cycles:    " << cpu->get_compute_cycles() << std::endl;
    std::cout << "3. Total Load/Store Instr:  Load:" << cpu->get_load_count() << " Store:" << cpu->get_store_count() << std::endl;
    std::cout << "4. Total Idle Cycles:       " << cpu->get_idle_cycles() << std::endl;
    std::cout << "5. Data Cache Hit/Miss:     " << cpu->get_cache_hits() << " / " << cpu->get_cache_misses() << std::endl;
    std::cout << "6. Data traffic (bytes):    " << bus->get_data_traffic() << std::endl; 
    std::cout << "7. Invalidations on bus:    " << 0 << std::endl;
    std::cout << "8. Private vs Shared Acc:   " << 0 << std::endl;
    std::cout << "DRAM accesses " << cpu->get_cache_misses() << std::endl;
    std::cout << "Writebacks " << cpu->get_dirty_evictions() << std::endl;

    return 0;
}
