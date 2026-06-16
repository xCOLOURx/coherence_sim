#pragma once
#include <cstdint>
#include <queue>

enum class BusRequestType { READ_BLOCK, WRITE_BACK };

struct BusRequest {
    int remaining_cycles;
    BusRequestType type;
    BusRequest(int cycles, BusRequestType t) : remaining_cycles(cycles), type(t) {}
};

class Bus {
public:
    Bus(int block_size);
    ~Bus();

    void add_request(BusRequestType type);
    void tick();

    bool is_busy() const;
    uint64_t get_data_traffic() const;

    
    uint64_t get_current_cycle() const { return current_cycle; }

private:
    int block_size;
    uint64_t data_traffic_bytes = 0;

    std::queue<BusRequest> request_queue;
    BusRequest* current_request = nullptr; 

    uint64_t current_cycle = 0;
};
