#include "il2cpp.h"
#include "offsets.h"
#include "memory.h"
#include "esp.h"

namespace chams {
    bool enabled = true;
    bool xray = true;

    static Il2CppObject* makeColor(float r, float g, float b, float a) {
        auto colorCls = il2cpp::find_class("UnityEngine", "Color");
        if (!colorCls) return nullptr;
        auto obj = il2cpp::object_new(colorCls);
        if (!obj) return nullptr;
        mem::write<float>((uintptr_t)obj + 0x10, r);
        mem::write<float>((uintptr_t)obj + 0x14, g);
        mem::write<float>((uintptr_t)obj + 0x18, b);
        mem::write<float>((uintptr_t)obj + 0x1C, a);
        return obj;
    }

    static void applyXRay(uintptr_t matObj) {
        if (!matObj) return;
        auto matCls = il2cpp::find_class("UnityEngine", "Material");
        if (!matCls) return;

        auto setInt = il2cpp::find_method(matCls, "SetInt", 2);
        if (setInt) {
            auto key1 = il2cpp::string_new("_ZTest");
            int ztest = 8;
            void* args[2] = { key1, &ztest };
            il2cpp::invoke(setInt, (Il2CppObject*)matObj, args);

            auto key2 = il2cpp::string_new("_Cull");
            int cull = 0;
            void* args2[2] = { key2, &cull };
            il2cpp::invoke(setInt, (Il2CppObject*)matObj, args2);

            auto key3 = il2cpp::string_new("_ZWrite");
            int zwrite = 0;
            void* args3[2] = { key3, &zwrite };
            il2cpp::invoke(setInt, (Il2CppObject*)matObj, args3);
        }

        auto setColor = il2cpp::find_method(matCls, "SetColor", 2);
        if (setColor) {
            auto color = makeColor(1.0f, 0.1f, 0.1f, 1.0f);
            if (color) {
                auto key = il2cpp::string_new("_Color");
                void* args[2] = { key, color };
                il2cpp::invoke(setColor, (Il2CppObject*)matObj, args);
            }
        }
    }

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
            bool isInactive = mem::read<uint8_t>(player + off::PL_IsInactive) != 0;
            if (isLocal || isInactive) continue;

            auto biped = (uintptr_t)mem::readPtr((uintptr_t)pc + off::PC_CharacterBiped);
            if (!biped) continue;
            // TODO: подмена материалов рендерера — заглушка
            (void)biped;
        }
    }
}
