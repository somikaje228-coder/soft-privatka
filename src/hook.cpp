#include "hook.h"
#include <sys/mman.h>
#include <cstring>
#include <pthread.h>

namespace hook {

    struct HookEntry {
        uintptr_t target;
        uintptr_t replacement;
        uintptr_t trampoline;
        uint8_t   original[16];
    };

    static HookEntry g_hooks[32];
    static int g_hookCount = 0;

    static void makeRWX(void* addr, size_t len) {
        uintptr_t page = (uintptr_t)addr & ~0xFFF;
        size_t pagesz = ((uintptr_t)addr + len - page + 0xFFF) & ~0xFFF;
        mprotect((void*)page, pagesz, PROT_READ | PROT_WRITE | PROT_EXEC);
    }

    bool install(uintptr_t target, uintptr_t replacement, uintptr_t* trampoline) {
        if (!target || !replacement || g_hookCount >= 32) return false;
        memcpy(g_hooks[g_hookCount].original, (void*)target, 16);
        g_hooks[g_hookCount].target = target;
        g_hooks[g_hookCount].replacement = replacement;

        makeRWX((void*)target, 32);

        uint8_t patch[16] = {
            0x50, 0x00, 0x00, 0x58,
            0x00, 0x02, 0x1F, 0xD6,
            0,0,0,0,0,0,0,0
        };
        *(uint64_t*)(patch + 8) = replacement;
        memcpy((void*)target, patch, 16);

        if (trampoline) *trampoline = 0;
        g_hookCount++;
        return true;
    }

    void uninstall(uintptr_t target) {
        for (int i = 0; i < g_hookCount; i++) {
            if (g_hooks[i].target == target) {
                memcpy((void*)target, g_hooks[i].original, 16);
                __builtin___clear_cache((char*)target, (char*)target + 16);
                return;
            }
        }
    }
}
