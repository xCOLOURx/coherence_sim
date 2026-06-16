#include "bus.h"
#include <iostream>

const int READ_BLOCK_PEN = 100;
const int WRITE_BACK_PEN = 100;

Bus::Bus(int block_size) : block_size(block_size) {}

Bus::~Bus() {
    if (current_request) {
        delete current_request;
        current_request = nullptr;
    }
}

void Bus::add_request(BusRequestType type) {
    if (type == BusRequestType::READ_BLOCK) {
        request_queue.emplace(READ_BLOCK_PEN, type);
        data_traffic_bytes += block_size;
    } else if (type == BusRequestType::WRITE_BACK) {
        request_queue.emplace(WRITE_BACK_PEN, type);
        data_traffic_bytes += block_size;
    } else {
        std::cerr << "Error: Unknown bus request type!" << std::endl;
    }
}

void Bus::tick() {
    current_cycle++;              // <--- add this first

    if (current_request) {
        if (--current_request->remaining_cycles <= 0) {
            delete current_request;
            current_request = nullptr;
        }
    }

    if (!current_request && !request_queue.empty()) {
        current_request = new BusRequest(request_queue.front());
        request_queue.pop();
    }
}

bool Bus::is_busy() const {
    return current_request != nullptr || !request_queue.empty();
}

uint64_t Bus::get_data_traffic() const {
    return data_traffic_bytes;
}
