// ==============================================================================
// StructOffsets.h — Offsets PUBG v4.5.0
// ==============================================================================

#ifndef STRUCT_OFFSETS_H
#define STRUCT_OFFSETS_H

#include <cstdint>

// ============================================================
// GWORLD / GNAMES
// ============================================================
namespace OffsetsGame {
    static uintptr_t GNames = 0xec73720;
    static uintptr_t GWorld = 0xf1fe880;
}

// ============================================================
// OFFSETS COMPLETS — PUBG v4.5.0
// ============================================================
namespace OffsetsAll64 {

    // ===== GAME =====
    static uintptr_t PlayerController = 0x30;
    static uintptr_t NetDriver = 0x38;
    static uintptr_t PersistentLevel = 0x30;
    static uintptr_t ServerConnection = 0x78;
    static uintptr_t STPlayerController = 0x4b18;
    static uintptr_t PlayerCameraManager = 0x548;
    static uintptr_t AcknowledgedPawn = 0x528;

    // ===== CHARACTER =====
    static uintptr_t Mesh = 0x510;
    static uintptr_t SkeletalMeshComponent = 0x510;
    static uintptr_t StaticMesh = 0x9a8;
    static uintptr_t STExtraBaseCharacter = 0x28c8;
    static uintptr_t CharacterMovement = 0x518;
    static uintptr_t MovementCharacter = 0x518;
    static uintptr_t RootComponent = 0x208;
    static uintptr_t MasterPoseComponent = 0x9a0;
    static uintptr_t Children = 0x1f8;
    static uintptr_t Position = 0x1e4;
    static uintptr_t Velocity = 0x18c;

    // ===== PLAYER =====
    static uintptr_t Health = 0xe60;
    static uintptr_t TeamID = 0x998;
    static uintptr_t PlayerName = 0x960;
    static uintptr_t bDead = 0xe7c;
    static uintptr_t bIsAI = 0xa59;
    static uintptr_t Role = 0x1a8;
    static uintptr_t PlayerUID = 0x988;
    static uintptr_t Nation = 0x970;
    static uintptr_t CurrentStates = 0x1058;
    static uintptr_t CurrentVehicle = 0xeb0;

    // ===== WEAPON =====
    static uintptr_t WeaponId = 0x1e0;
    static uintptr_t WeaponEntityComp = 0x860;
    static uintptr_t CurrWeapon = 0x5d8;
    static uintptr_t CurrentWeaponReplicated = 0x5d8;
    static uintptr_t ShootWeaponEntityComp = 0x1370;
    static uintptr_t WeaponManagerComponent = 0x2608;
    static uintptr_t CurBulletNumInClip = 0x8;
    static uintptr_t CurUseWeaponLogicSocketRep = 0x320;
    static uintptr_t bIsWeaponFiring = 0x1830;
    static uintptr_t bIsGunADS = 0x1134;
    static uintptr_t ShootMode = 0x10e9;
    static uintptr_t BulletFireSpeed = 0x560;
    static uintptr_t ShootInterval = 0x5a0;
    static uintptr_t BulletTrackDistanceFix = 0x930;

    // ===== RECOIL =====
    static uintptr_t AccessoriesVRecoilFactor = 0xbc8;
    static uintptr_t AccessoriesHRecoilFactor = 0xbd0;
    static uintptr_t AccessoriesRecoveryFactor = 0xbcc;
    static uintptr_t GameDeviationFactor = 0xc2c;
    static uintptr_t RecoilKickADS = 0xcf0;
    static uintptr_t ExtraHitPerformScale = 0xcf8;
    static uintptr_t AnimationKick = 0xcf4;
    static uintptr_t SRecoilInfo = 0xb60;

    // ===== CAMERA =====
    static uintptr_t POV = 0x10;
    static uintptr_t MinimalViewInfo = 0x10;
    static uintptr_t CameraCache = 0x520;
    static uintptr_t FieldOfView = 0x39c;
    static uintptr_t ViewPitchMin = 0x1d4c;
    static uintptr_t ViewPitchMax = 0x1d50;
    static uintptr_t ViewYawMin = 0x1d54;
    static uintptr_t ViewYawMax = 0x1d58;
    static uintptr_t ControlRotation = 0x4e0;
    static uintptr_t Controller = 0x4e8;

    // ===== VEHICLE =====
    static uintptr_t VHealth = 0x354;
    static uintptr_t VHealthMax = 0x350;
    static uintptr_t VFuel = 0x43c;
    static uintptr_t VFuelMax = 0x438;
    static uintptr_t VehicleCommon = 0xc08;
    static uintptr_t bIsEngineStarted = 0xbc8;
    static uintptr_t ExtraBoostFactor = 0x20a4;

    // ===== OTHER =====
    static uintptr_t LastRenderTime = 0x488;
    static uintptr_t GameReplayType = 0xa1c;
    static uintptr_t MaxBulletImpactFXClampDistance = 0xce0;
    static uintptr_t CustomTimeDilation = 0xe4;
    static uintptr_t NearDeathBreath = 0x1c30;
    static uintptr_t NearDeathComponent = 0x1c18;
    static uintptr_t BreathMax = 0x1cc;
    static uintptr_t ReplicatedMovement = 0x110;
    static uintptr_t FixAttachInfoList = 0x200;
    static uintptr_t UploadInterval = 0x1e0;
    static uintptr_t PickUpDataList = 0x968;
    static uintptr_t SwitchWeaponSpeedScale = 0x2c3c;
    static uintptr_t ThirdPersonCameraComponent = 0x1d78;
    static uintptr_t DrawShootLineTime = 0x13c;

    // ===== AIMBOT =====
    static uintptr_t ShellCode_Aim3DPosition = 0x20;
    static uintptr_t TargetFunc = 0x6E45D20;
    static uintptr_t Patch1 = 0x6E45704;
    static uintptr_t PartHitComponent = 0x10D8;
    static uintptr_t ConfigCollisionDistSqAngles = 0x1F8;
}

#endif