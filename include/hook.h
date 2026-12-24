#pragma once
#include <cstdint>

namespace hook {
    bool install(uintptr_t target, uintptr_t replacement, uintptr_t* trampoline);
    void uninstall(uintptr_t target);
}
