// ==============================================================================
// OtherOffset.h — Offsets supplémentaires (Aimbot)
// ==============================================================================

#ifndef ZERO_PV_OTHEROFFSET_H
#define ZERO_PV_OTHEROFFSET_H

#include <stdint.h>
#include <algorithm>

namespace OffsetsAllBt64 {

    // ===== CODES =====
    static uint32_t kTargetFuncShellCode[11] = {
        0x10000100,
        0xBD400003,
        0xBD400404,
        0xBD400805,
        0x4EA31C60,
        0x4EA41C81,
        0x4EA51CA2,
        0xD65F03C0,
        0x00000000,
        0x00000000,
        0x00000000
    };

    static uint32_t kTargetFuncOrigCode[11] = {};
    static uint32_t BypassBT_patch[2] = {0x910003FF, 0x8A010021};
    static uint32_t BypassBT_orig[2] = {};

    static uintptr_t ps_ShellCode_Aim3DPosition = 0x20;
    static uintptr_t ps_Global_TargetFunc = 0x6E45D20;
    static uintptr_t ps_Global_Patch1 = 0x6E45704;
    static uintptr_t ps_ASTExtraCharacter_PartHitComponent = 0x10D8;
    static uintptr_t ps_UPartHitComponent_ConfigCollisionDistSqAngles = 0x1F8;

    // ===== FONCTION =====
    void GameType64(int a) {
        if (a == 1) {
            // PUBG Global
            ps_Global_TargetFunc = 0x6E45D20;
            ps_Global_Patch1 = 0x6E45704;
            ps_ASTExtraCharacter_PartHitComponent = 0x10D8;
        } else if (a == 2) {
            // VNG
            ps_Global_TargetFunc = 0x6C06F44;
            ps_Global_Patch1 = 0x6C06928;
            ps_ASTExtraCharacter_PartHitComponent = 0x1118;
        } else if (a == 3) {
            // BGMI
            ps_Global_TargetFunc = 0x6861698;
            ps_Global_Patch1 = 0x686112C;
        }
    }
}

#endif