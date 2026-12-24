#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include <CoreGraphics/CoreGraphics.h>

namespace esp {
    extern bool enabled, drawBox, drawLine, drawHp, drawName, drawDist;

    struct PlayerInfo {
        uintptr_t controller;
        uintptr_t player;
        float x, y, z;
        float health, maxHealth;
        bool isLocal;
        bool isInactive;
        uint8_t team;
        std::string name;
    };

    std::vector<PlayerInfo> collect();
    void render(CGContextRef ctx, int w, int h,
                const std::vector<PlayerInfo>& players,
                const float* viewMat, const float* projMat);
}

namespace shield {
    extern bool enabled;
    void tick();
}

namespace chams {
    extern bool enabled;
    extern bool xray;
    void tick();
}
