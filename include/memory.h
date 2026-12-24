#pragma once
#include <cstdint>

namespace mem {
    template<typename T>
    inline T read(uintptr_t addr) {
        if (!addr) return T{};
        return *(T*)addr;
    }
    template<typename T>
    inline void write(uintptr_t addr, T value) {
        if (!addr) return;
        *(T*)addr = value;
    }
    inline void* readPtr(uintptr_t addr) {
        return (void*)read<uintptr_t>(addr);
    }
    inline bool valid(uintptr_t addr) {
        return addr > 0x1000 && addr < 0x8000000000ULL;
    }
}
