#include "il2cpp.h"
#include "offsets.h"
#include "memory.h"
#include "esp.h"

namespace shield {
    bool enabled = true;

    void tick() {
        if (!enabled) return;
        auto mgrClass = il2cpp::find_class("", "PlayerManager");
        if (!mgrClass) return;
        auto mgr = il2cpp::get_static_instance(mgrClass);
        if (!mgr) return;
        auto getControllers = il2cpp::find_method(mgrClass, "get_Controllers", 0);
        if (!getControllers) return;
        auto list = il2cpp::invoke(getControllers, mgr, nullptr);
        if (!list) return;

        auto items = mem::readPtr((uintptr_t)list + 0x10);
        auto size  = mem::read<int>((uintptr_t)list + 0x18);
        if (!items || size <= 0 || size > 128) return;

        auto ptrs = mem::readPtr((uintptr_t)items + 0x10);
        for (int i = 0; i < size; i++) {
            auto pc = mem::readPtr((uintptr_t)ptrs + i * 8);
            if (!pc) continue;
            auto player = (uintptr_t)mem::readPtr((uintptr_t)pc + off::PC_Player);
            if (!player) continue;
            bool isLocal = mem::read<uint8_t>(player + off::PL_IsLocal) != 0;
            if (!isLocal) continue;

            float maxHp = mem::read<float>((uintptr_t)pc + off::PC_Armor);
            if (maxHp <= 0) maxHp = 100.0f;
            float curHp = mem::read<float>((uintptr_t)pc + off::PC_Health);
            if (curHp < maxHp) {
                mem::write<float>((uintptr_t)pc + off::PC_Health, maxHp);
            }
            break;
        }
    }
}
