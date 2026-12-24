#pragma once
#include <cstdint>

namespace off {
    constexpr uint32_t PC_MaxCtHealth        = 0x010;
    constexpr uint32_t PC_MaxTrHealth        = 0x014;
    constexpr uint32_t PC_MainCameraHolder   = 0x028;
    constexpr uint32_t PC_FpsCameraHolder    = 0x030;
    constexpr uint32_t PC_CharacterBiped     = 0x038;
    constexpr uint32_t PC_ArmsBiped          = 0x040;
    constexpr uint32_t PC_FpsDirective       = 0x048;
    constexpr uint32_t PC_ReconnectedInstance= 0x050;
    constexpr uint32_t PC_Team               = 0x051;
    constexpr uint32_t PC_MainCamera         = 0x058;
    constexpr uint32_t PC_FpsCamera          = 0x060;
    constexpr uint32_t PC_PlayerMarkerTrigger= 0x068;
    constexpr uint32_t PC_Transform          = 0x070;
    constexpr uint32_t PC_Controllers        = 0x078;
    constexpr uint32_t PC_ControllerByType   = 0x080;
    constexpr uint32_t PC_LocalTime          = 0x088;
    constexpr uint32_t PC_SoundController    = 0x090;
    constexpr uint32_t PC_AimController      = 0x098;
    constexpr uint32_t PC_WeaponryController = 0x0A0;
    constexpr uint32_t PC_MecanimController  = 0x0A8;
    constexpr uint32_t PC_MovementController = 0x0B0;
    constexpr uint32_t PC_ArmsAnimController = 0x0B8;
    constexpr uint32_t PC_HitController      = 0x0C0;
    constexpr uint32_t PC_PlayerOcclusion    = 0x0C8;
    constexpr uint32_t PC_NetworkController  = 0x0D0;
    constexpr uint32_t PC_BipedMap           = 0x0D8;
    constexpr uint32_t PC_IsCharacterVisible = 0x0E0;
    constexpr uint32_t PC_MeshLodGroup       = 0x0E8;
    constexpr uint32_t PC_CharacterMeshLod   = 0x0F0;
    constexpr uint32_t PC_IsPreInitialized   = 0x0F8;
    constexpr uint32_t PC_ViewMode           = 0x0FC;
    constexpr uint32_t PC_PhotonView         = 0x100;
    constexpr uint32_t PC_PlayerId           = 0x108;
    constexpr uint32_t PC_PlayerViewId       = 0x10C;
    constexpr uint32_t PC_Player             = 0x110;
    constexpr uint32_t PC_Health             = 0x234;
    constexpr uint32_t PC_Armor              = 0x354;

    constexpr uint32_t PL_ActorID            = 0x010;
    constexpr uint32_t PL_Name               = 0x018;
    constexpr uint32_t PL_UserId             = 0x020;
    constexpr uint32_t PL_IsLocal            = 0x028;
    constexpr uint32_t PL_IsInactive         = 0x029;
    constexpr uint32_t PL_CustomProperties   = 0x030;
    constexpr uint32_t PL_TagObject          = 0x038;

    constexpr uint32_t BIPED_HeadYOffset     = 1.55f;

    constexpr uint32_t CAM_ViewMatrix        = 0x80;
    constexpr uint32_t CAM_ProjMatrix        = 0xC0;

    constexpr uint32_t MOVE_SyncTranslation  = 0x88;
}
