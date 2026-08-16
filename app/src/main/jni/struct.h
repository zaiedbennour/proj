// ==============================================================================
// struct.h — Version améliorée
// ==============================================================================

#ifndef BYDWOZ_STRUCT_H
#define BYDWOZ_STRUCT_H

#include "class.h"
#include <string>

// ===== CONFIGURATION =====
#define maxplayerCount 200      // ← AUGMENTÉ
#define maxvehicleCount 50
#define maxitemsCount 800       // ← AUGMENTÉ
#define maxgrenadeCount 10
#define maxzonesCount 10
#define maxboxitemsCount 10

// ===== PLAYER BONE =====
struct PlayerBone {
    bool isBone = false;
    Vec2 neck;
    Vec2 cheast;
    Vec2 pelvis;
    Vec2 lSh;
    Vec2 rSh;
    Vec2 lElb;
    Vec2 rElb;
    Vec2 lWr;
    Vec2 rWr;
    Vec2 lTh;
    Vec2 rTh;
    Vec2 lKn;
    Vec2 rKn;
    Vec2 lAn;
    Vec2 rAn;
    Vec2 head;
};

// ===== PLAYER WEAPON =====
struct PlayerWeapon {
    bool isWeapon = false;
    int id;
    int ammo;
    int ammo2 = 0;              // ← AJOUTÉ (munitions max)
};

// ===== MODE =====
enum Mode {
    InitMode = 1,
    ESPMode = 2,
    HackMode = 3,
    StopMode = 4,
};

// ===== OPTIONS =====
struct Options {
    int aimbotmode;
    int openState;
    int aimT;
    int aimingState;
    bool ignoreBot;
    bool tracingStatus;
    int priority;
    bool pour;
    int aimingRange;
    int aimingDist;
    int aimingSpeed;
    int touchSpeed;
    int recCompe;
    int aimBullet;
    bool ignoreAi;
    float Smoothing;
    bool InputInversion;
    int touchSize;
    int touchX;
    int touchY;
    int recCompe1;
    int recCompe2;
    float recScope[9];
    bool customScope;
    bool prediction;
};

// ===== OTHER FEATURE =====
struct OtherFeature {
    bool InstantHit;
    bool FastShootInterval;
    bool LessRecoil;
    bool ZeroRecoil;
    bool HitX;
    bool SmallCrosshair;
    bool NoShake;
    bool Aimbot;
    bool FastSwitchWeapon;
    int WideView;
    bool ShowDamage;
    bool TurboV70;
    int clothes;
    int bag;
    int helmet;
};

// ===== REQUEST =====
struct Request {
    int Mode;
    Options options;
    OtherFeature otherFeature;
    int ScreenWidth;
    int ScreenHeight;
    Vec2 radarPos;
    float radarSize;
};

// ===== VEHICLE DATA =====
struct VehicleData {
    char VehicleName[50];
    float Distance;
    float Fuel;
    float Health;
    Vec3 Location;
};

// ===== ITEM DATA =====
struct ItemData {
    char ItemName[50];
    float Distance;
    Vec3 Location;
};

// ===== GRENADE DATA =====
struct GrenadeData {
    int type;
    float Distance;
    Vec3 Location;
};

// ===== ZONE DATA =====
struct ZoneData {
    float Distance;
    Vec3 Location;
};

// ===== PLAYER DATA =====
struct PlayerData {
    char PlayerNameByte[100];
    char PlayerNation[100];
    char PlayerUID[100];
    int TeamID;
    int States;
    float Health;
    float Healthy;
    float HealthKnock;
    float HealthKnockMax;
    Vec2 RadarPosition;
    int EnemyPoseSate;
    float Distance;
    bool isBot;
    bool isVisible;
    Vec4 Precise;
    Vec3 HeadLocation;
    Vec2 RadarLocation;
    PlayerWeapon Weapon;
    PlayerBone Bone;
    int StatusPlayer;
    
    // ===== NOUVEAUX CHAMPS =====
    float Armor;                // ← AJOUTÉ
    bool isAiming;              // ← AJOUTÉ
    bool isFiring;              // ← AJOUTÉ
    bool inVehicle;             // ← AJOUTÉ
    int KillCount;              // ← AJOUTÉ
};

// ===== BOX ITEM DATA =====
struct BoxItemData {
    int itemCount;
    int itemID[50];
    float Distance;
    Vec3 Location;
};

// ===== RESPONSE =====
struct Response {
    bool Success;
    bool InLobby;
    int Turbopro;
    int PlayerCount;
    int VehicleCount;
    int ItemsCount;
    int BoxItemsCount;
    int GrenadeCount;
    int ZoneCount;
    int GameID;
    int AliveTeam;
    int PlayerNum;
    int RealPlayer;
    int ElapsedTime;
    float fov;
    PlayerData Players[maxplayerCount];
    VehicleData Vehicles[maxvehicleCount];
    ItemData Items[maxitemsCount];
    GrenadeData Grenade[maxgrenadeCount];
    ZoneData Zones[maxzonesCount];
    BoxItemData BoxItems[maxboxitemsCount];
    
    // ===== NOUVEAUX CHAMPS =====
    float GameTime;             // ← AJOUTÉ
    int AliveCount;             // ← AJOUTÉ
    bool IsMatchStarted;        // ← AJOUTÉ
    int MyTeamID;               // ← AJOUTÉ
};

#endif