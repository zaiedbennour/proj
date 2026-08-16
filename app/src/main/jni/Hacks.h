// ==============================================================================
// Hacks.h — Version COMPLÈTE avec DEBUG + ESP VISUEL
// ==============================================================================

#ifndef BETA_ESP_IMPORTANT_HACKS_H
#define BETA_ESP_IMPORTANT_HACKS_H

#include "socket.h"
#include "Color.h"
#include "items.h"
#include "Vector3.hpp"
#include "timer.h"
#include "Login.h"
#include "StructOffsets.h"
#include "OtherOffset.h"

timer FPS限制;

Color clrEnemy, clrEdge, clrBox, clrAlert, clr, clrTeam, clrDist, clrHealth, clrText, grenadeColor, clrtanda;
float h, w, x, y, z, magic_number, mx, my, top, bottom, textsize, mScale, skelSize;

Options options {1,-1,-1,3,false,false,1,false,200,200,700, 19,19,-1,false};
OtherFeature otherFeature{false,false,false,false,false};

int botCount, playerCount;
Response response;
Request request;
char extra[30];
char text[100];
int hCounter = 50;

Color colorByDistance(int distance, int alpha) {
    Color clrDistance;
    if (distance < 600)
        clrDistance = Color::Yellow(255);
    if (distance < 300)
        clrDistance = Color::Orange(255);
    if (distance < 150)
        clrDistance = Color::Red(255);
    return clrDistance;
}

bool isOutsideSafeZone(Vec2 pos, Vec2 screen) {
    if (pos.y < 0) return true;
    if (pos.x > screen.x) return true;
    if (pos.y > screen.y) return true;
    return pos.x < 0;
}

std::string playerstatus(int GetEnemyState) {
    switch (GetEnemyState) {
        case 520:
        case 544:
        case 656:
        case 521:
        case 528:
        case 3145736:
            return "Aiming";
            break;
        default:
            return "";
            break;
    }
}

Vec2 calculatePosition(const Vec2 &center, float radius, float angleDegrees) {
    float angleRadians = angleDegrees * (M_PI / 180.0f);
    float x = center.x + radius * cos(angleRadians);
    float y = center.y + radius * sin(angleRadians);
    return Vec2(x, y);
}

bool colorPosCenter(float sWidth, float smMx, float sHeight, float posT, float eWidth, float emMx,
                    float eHeight, float posB) {
    if (sWidth >= smMx && sHeight >= posT && eWidth <= emMx && eHeight <= posB) {
        return true;
    }
    return false;
}

Vec2 pushToScreenBorder(const Vec2 &location, const Vec2 &screen, float offset, float scale = 2.0f) {
    Vec2 center(screen.x / 2, screen.y / 2);
    float angle = atan2(location.y - center.y, location.x - center.x) * (180.0f / M_PI);
    return calculatePosition(center, offset * scale, angle);
}

void DrawRadar(ESP canvas, Vec2 Location, Vec2 Pos, float Size, Color clr, int TeamID) {
    canvas.DrawFilledRoundRect(Color::White(255), {Pos.x - Size / 25, Pos.y - Size / 25}, {Pos.x + Size / 25, Pos.y + Size / 25});
    canvas.DrawFillCircle(Color(clr.r, clr.g, clr.b, 255), Location, Size / 10, 0.5);
    if (isPlayerName) {
        canvas.DrawText(Color::White(255), std::to_string(TeamID).c_str(), Location, Size / 10);
    }
}

// ============================================================
// DRAW ESP — VERSION COMPLÈTE
// ============================================================
void DrawESP(ESP esp, int screenWidth, int screenHeight) {

    // ===== 1. FORCER TOUTES LES VARIABLES =====
    xConnected = true;
    xServerConnection = true;
    memek = true;
    DaddyXerr0r = true;
    response.Success = true;
    
    // ===== 2. FORCER LES OPTIONS ESP =====
    isSkeleton = true;
    isPlayerHead = true;
    isPlayerBox = true;
    isPlayerLine = true;
    isPlayerHealth = true;
    isPlayerName = true;
    isPlayerDistance = true;
    isPlayerWeapon = true;
    isPlayerWeaponIcon = true;
    is360Alertv2 = true;
    isGrenadeWarning = true;
    
    // ===== 3. AFFICHER LE DEBUG =====
    char statusBuf[128];
    snprintf(statusBuf, sizeof(statusBuf), 
             "STATUS: memek=%d xConnected=%d Success=%d",
             memek, xConnected, response.Success);
    esp.DrawText(Color::Green(255), statusBuf, 
                 Vec2(screenWidth/2, screenHeight/10), screenHeight/35);
    
    char offsetBuf[128];
    snprintf(offsetBuf, sizeof(offsetBuf),
             "OFFSETS: GWorld=0x%lX Health=0x%lX TeamID=0x%lX",
             OffsetsGame::GWorld, OffsetsAll64::Health, OffsetsAll64::TeamID);
    esp.DrawText(Color::Cyan(255), offsetBuf, 
                 Vec2(screenWidth/2, screenHeight/8), screenHeight/35);
    
    char socketBuf[128];
    snprintf(socketBuf, sizeof(socketBuf), "Socket: %s", clientD > 0 ? "✅ CONNECTED" : "❌ DISCONNECTED");
    esp.DrawText(clientD > 0 ? Color::Green(255) : Color::Red(255), socketBuf, 
                 Vec2(screenWidth/2, screenHeight/6.5), screenHeight/35);
    
    // ===== 4. ENVOYER LA REQUÊTE =====
    request.ScreenHeight = screenHeight;
    request.ScreenWidth = screenWidth;
    request.options = options;
    request.otherFeature = otherFeature;
    request.Mode = InitMode;

    int sendResult = send((void *) &request, sizeof(request));
    char sendBuf[128];
    snprintf(sendBuf, sizeof(sendBuf), "Send: %s (%d)", sendResult > 0 ? "✅" : "❌", sendResult);
    esp.DrawText(sendResult > 0 ? Color::Green(255) : Color::Red(255), sendBuf, 
                 Vec2(screenWidth/2, screenHeight/5.5), screenHeight/35);
    
    if (sendResult <= 0) {
        esp.DrawText(Color::Red(255), "❌ SEND FAILED — Daemon not running!", 
                     Vec2(screenWidth/2, screenHeight/3), screenHeight/25);
        return;
    }
    
    // ===== 5. RECEVOIR LA RÉPONSE =====
    size_t recvResult = receive((void *) &response);
    char recvBuf[128];
    snprintf(recvBuf, sizeof(recvBuf), "Receive: %s (%zu bytes)", recvResult > 0 ? "✅" : "❌", recvResult);
    esp.DrawText(recvResult > 0 ? Color::Green(255) : Color::Red(255), recvBuf, 
                 Vec2(screenWidth/2, screenHeight/4.8), screenHeight/35);
    
    if (recvResult == 0) {
        esp.DrawText(Color::Red(255), "❌ RECEIVE FAILED — No data from daemon!", 
                     Vec2(screenWidth/2, screenHeight/3), screenHeight/25);
        return;
    }
    
    // ===== 6. AFFICHER LE NOMBRE DE JOUEURS =====
    char playerBuf[128];
    snprintf(playerBuf, sizeof(playerBuf), "Players: %d | Bots: %d | Items: %d",
             response.PlayerCount, response.PlayerCount - playerCount, response.ItemsCount);
    esp.DrawText(Color::Yellow(255), playerBuf, 
                 Vec2(screenWidth/2, screenHeight/4.2), screenHeight/35);
    
    // ===== 7. SI PAS DE JOUEURS =====
    if (response.PlayerCount == 0) {
        esp.DrawText(Color::Orange(255), "👤 No players — Launch a game!", 
                     Vec2(screenWidth/2, screenHeight/3.5), screenHeight/25);
        return;
    }
    
    // ===== 8. AFFICHER LES JOUEURS (VISUEL) =====
    float mScaleY = screenHeight / (float) 1080;
    mScale = screenHeight / (float) 1080;
    skelSize = (mScale * 1.5f);
    float BoxSize = (mScaleY * 2.0f);
    textsize = screenHeight / 50;
    Vec2 screen(screenWidth, screenHeight);
    
    botCount = 0;
    playerCount = 0;
    
    for (int i = 0; i < response.PlayerCount; i++) {
        PlayerData Player = response.Players[i];
        x = Player.HeadLocation.x;
        y = Player.HeadLocation.y;

        sprintf(extra, "%0.0fM", Player.Distance);
        float magic_number = (response.Players[i].Distance * response.fov);
        float namewidht = (screenWidth / 6) / magic_number;
        float pp2 = namewidht / 2;
        float mx = (screenWidth / 4) / magic_number;
        float my = (screenWidth / 1.38) / magic_number;
        float top = y - my + (screenWidth / 1.7) / magic_number;
        float bottom = response.Players[i].Bone.lAn.y + my - (screenWidth / 1.7) / magic_number;
        clrDist = colorByDistance((int) Player.Distance, 255);
        clrAlert = _clrID((int) Player.TeamID, 80);
        clrTeam = _clrID((int) Player.TeamID, 150);
        clr = _clrID((int) Player.TeamID, 200);
        Vec2 location(x, y);
        float textsize = screenHeight / 50;
        bool playerInCenter = colorPosCenter(screenWidth / 2, x - mx,
                                             screenHeight / 2, top,
                                             screenWidth / 2,
                                             x + mx, screenHeight / 2, bottom);

        if (Player.isBot) {
            botCount++;
            clrEnemy = Color::White(255);
            clrEdge = Color::White(80);
            clrBox = Color::White(255);
            clrText = Color::Black(255);
        } else {
            playerCount++;
            clrEnemy = clrDist;
            clrEdge = clrAlert;
            clrBox = Color::Red(255);
            clrText = Color::White(255);
        }

        if (true) {
            clrEnemy = playerInCenter ? Color::Green(255) : clrEnemy;
            clrBox = playerInCenter ? Color::Green(255) : clrBox;
            clrText = playerInCenter ? Color::Green(255) : clrText;
            clrtanda = playerInCenter ? Color::White(255) : Color::Green(255);
        }

        if (response.Players[i].HeadLocation.z != 1) {
            if (x > -50 && x < screenWidth + 50) {

                // ===== SKELETON (BONES) =====
                if (isSkeleton && Player.Bone.isBone) {
                    float skelSize = (mScaleY * 2.0f);
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.neck.x, response.Players[i].Bone.neck.y),
                                 Vec2(response.Players[i].Bone.cheast.x, response.Players[i].Bone.cheast.y));
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.cheast.x, response.Players[i].Bone.cheast.y),
                                 Vec2(response.Players[i].Bone.pelvis.x, response.Players[i].Bone.pelvis.y));
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.neck.x, response.Players[i].Bone.neck.y),
                                 Vec2(response.Players[i].Bone.lSh.x, response.Players[i].Bone.lSh.y));
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.neck.x, response.Players[i].Bone.neck.y),
                                 Vec2(response.Players[i].Bone.rSh.x, response.Players[i].Bone.rSh.y));
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.lSh.x, response.Players[i].Bone.lSh.y),
                                 Vec2(response.Players[i].Bone.lElb.x, response.Players[i].Bone.lElb.y));
                    esp.DrawFilledCircle(clrtanda,
                                         Vec2(response.Players[i].Bone.lWr.x, response.Players[i].Bone.lWr.y),
                                         screenHeight / 20 / magic_number);
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.rSh.x, response.Players[i].Bone.rSh.y),
                                 Vec2(response.Players[i].Bone.rElb.x, response.Players[i].Bone.rElb.y));
                    esp.DrawFilledCircle(clrtanda,
                                         Vec2(response.Players[i].Bone.rWr.x, response.Players[i].Bone.rWr.y),
                                         screenHeight / 20 / magic_number);
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.lElb.x, response.Players[i].Bone.lElb.y),
                                 Vec2(response.Players[i].Bone.lWr.x, response.Players[i].Bone.lWr.y));
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.rElb.x, response.Players[i].Bone.rElb.y),
                                 Vec2(response.Players[i].Bone.rWr.x, response.Players[i].Bone.rWr.y));
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.pelvis.x, response.Players[i].Bone.pelvis.y),
                                 Vec2(response.Players[i].Bone.lTh.x, response.Players[i].Bone.lTh.y));
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.pelvis.x, response.Players[i].Bone.pelvis.y),
                                 Vec2(response.Players[i].Bone.rTh.x, response.Players[i].Bone.rTh.y));
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.lTh.x, response.Players[i].Bone.lTh.y),
                                 Vec2(response.Players[i].Bone.lKn.x, response.Players[i].Bone.lKn.y));
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.rTh.x, response.Players[i].Bone.rTh.y),
                                 Vec2(response.Players[i].Bone.rKn.x, response.Players[i].Bone.rKn.y));
                    esp.DrawFilledCircle(clrtanda,
                                         Vec2(response.Players[i].Bone.lAn.x, response.Players[i].Bone.lAn.y),
                                         screenHeight / 20 / magic_number);
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.lKn.x, response.Players[i].Bone.lKn.y),
                                 Vec2(response.Players[i].Bone.lAn.x, response.Players[i].Bone.lAn.y));
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(response.Players[i].Bone.rKn.x, response.Players[i].Bone.rKn.y),
                                 Vec2(response.Players[i].Bone.rAn.x, response.Players[i].Bone.rAn.y));
                    esp.DrawFilledCircle(clrtanda,
                                         Vec2(response.Players[i].Bone.rAn.x, response.Players[i].Bone.rAn.y),
                                         screenHeight / 20 / magic_number);
                }

                // ===== PLAYER BOX =====
                if (isPlayerBox) {
                    esp.DrawLine(clrBox, BoxSize,
                                 Vec2(x + pp2, top),
                                 Vec2(x + namewidht, top));
                    esp.DrawLine(clrBox, BoxSize,
                                 Vec2(x - pp2, top),
                                 Vec2(x - namewidht, top));
                    esp.DrawLine(clrBox, BoxSize,
                                 Vec2(x + namewidht, top),
                                 Vec2(x + namewidht, top + pp2));
                    esp.DrawLine(clrBox, BoxSize,
                                 Vec2(x - namewidht, top),
                                 Vec2(x - namewidht, top + pp2));
                    esp.DrawLine(clrBox, BoxSize,
                                 Vec2(x + pp2, bottom),
                                 Vec2(x + namewidht, bottom));
                    esp.DrawLine(clrBox, BoxSize,
                                 Vec2(x - pp2, bottom),
                                 Vec2(x - namewidht, bottom));
                    esp.DrawLine(clrBox, BoxSize,
                                 Vec2(x - namewidht, bottom),
                                 Vec2(x - namewidht, bottom - pp2));
                    esp.DrawLine(clrBox, BoxSize,
                                 Vec2(x + namewidht, bottom),
                                 Vec2(x + namewidht, bottom - pp2));
                }

                // ===== PLAYER LINE =====
                if (isPlayerLine) {
                    esp.DrawLine(clrBox, skelSize,
                                 Vec2(screenWidth / 2, screenHeight / 9),
                                 Vec2(x, top - screenHeight / 31));
                }

                // ===== PLAYER HEALTH =====
                if (isPlayerHealth) {
                    float healthLength = screenWidth / 24;
                    float healthWidth = screenWidth / 200;
                    float healthX = response.Players[i].Bone.cheast.x + mx - (screenHeight / 50) / magic_number;
                    float distance = response.Players[i].Distance;

                    if (response.Players[i].Health < 25)
                        clrHealth = Color(255, 0, 0, 185);
                    else if (response.Players[i].Health < 50)
                        clrHealth = Color(255, 204, 0, 185);
                    else if (response.Players[i].Health < 75)
                        clrHealth = Color(255, 255, 0, 185);
                    else
                        clrHealth = Color(34, 214, 97, 225);

                    if (response.Players[i].Health == 0) {
                        esp.DrawText(Color(255, 0, 0), "Knock",
                                     Vec2(healthX, response.Players[i].Bone.cheast.y), textsize);
                    } else {
                        if (distance <= 50) {
                            float healthHeight = mScale * (screenHeight / 10);
                            float healthY = response.Players[i].Bone.pelvis.y - healthHeight / 2;
                            float healthHeightFilled = (healthHeight * response.Players[i].Health) / 100;
                            esp.DrawFilledRect(clrHealth,
                                               Vec2(healthX, healthY + (healthHeight - healthHeightFilled)),
                                               Vec2(healthX + healthWidth, healthY + healthHeight));
                            esp.DrawRect(Color(0, 0, 0), screenHeight / 640,
                                         Vec2(healthX, healthY),
                                         Vec2(healthX + healthWidth, healthY + healthHeight));
                        } else {
                            esp.DrawFilledRect(clrAlert,
                                               Vec2(x - healthLength, top - screenHeight / 30),
                                               Vec2(x - healthLength + (2 * healthLength) * response.Players[i].Health / 100,
                                                    top - screenHeight / 225));
                            esp.DrawRect(Color(0, 0, 0), screenHeight / 640,
                                         Vec2(x - healthLength, top - screenHeight / 30),
                                         Vec2(x + healthLength, top - screenHeight / 255));
                        }
                    }
                }

                // ===== PLAYER HEAD =====
                if (isPlayerHead) {
                    esp.DrawFilledCircle(clrEdge, Vec2(response.Players[i].HeadLocation.x, response.Players[i].HeadLocation.y), screenHeight / 12 / magic_number);
                }

                // ===== PLAYER NAME =====
                if (isPlayerName && response.Players[i].isBot) {
                    sprintf(extra, "Bot");
                    esp.DrawText(Color(255, 255, 255), extra, Vec2(x, top - 12), textsize);
                } else if (isPlayerName) {
                    esp.DrawName(Color().White(255),
                                 response.Players[i].PlayerNameByte,
                                 response.Players[i].TeamID,
                                 Vec2(response.Players[i].HeadLocation.x, top - 12),
                                 textsize);
                }

                // ===== PLAYER DISTANCE =====
                if (isPlayerDistance) {
                    sprintf(extra, "%0.0f M", response.Players[i].Distance);
                    esp.DrawText(Color(247, 175, 63, 255), extra,
                                 Vec2(x, bottom + screenHeight / 45),
                                 textsize);
                }

                // ===== PLAYER WEAPON =====
                if (isPlayerWeapon && response.Players[i].Weapon.isWeapon) {
                    if (Player.Distance <= 50) {
                        esp.DrawWeapon(Color(247, 175, 63, 255),
                                       response.Players[i].Weapon.id,
                                       response.Players[i].Weapon.ammo,
                                       response.Players[i].Weapon.ammo,
                                       Vec2(x, top - 45), textsize);
                    } else {
                        esp.DrawWeapon(Color(247, 175, 63, 255),
                                       response.Players[i].Weapon.id,
                                       response.Players[i].Weapon.ammo,
                                       response.Players[i].Weapon.ammo,
                                       Vec2(x - 45, top - 45), textsize);
                    }
                }

                // ===== PLAYER WEAPON ICON =====
                if (isPlayerWeaponIcon && response.Players[i].Weapon.isWeapon) {
                    esp.DrawWeaponIcon(response.Players[i].Weapon.id,
                                       Vec2(x - screenWidth / 45,
                                            top - screenHeight / 15));
                }

            } // OnScreen

            // ===== 360° ALERT =====
            if (is360Alertv2) {
                if (response.Players[i].HeadLocation.z == 1.0f) {
                    if (x > screenWidth - screenWidth / 12) x = screenWidth - screenWidth / 120;
                    else if (x < screenWidth / 120) x = screenWidth / 12;
                    if (y < screenHeight / 1) {
                        esp.DrawFilledCircle(clrAlert, Vec2(screenWidth - x, screenHeight - screenHeight / 20), screenHeight / 20);
                        sprintf(extra, "%0.0fM", response.Players[i].Distance);
                        esp.DrawText(Color(255, 255, 255, 255), extra, Vec2(screenWidth - x, screenHeight - screenHeight / 20), textsize);
                    } else {
                        esp.DrawFilledCircle(clrAlert, Vec2(screenWidth - x, screenHeight / 20), screenHeight / 20);
                        sprintf(extra, "%0.0fM", response.Players[i].Distance);
                        esp.DrawText(Color(255, 255, 255, 255), extra, Vec2(screenWidth - x, screenHeight / 20), textsize);
                    }
                } else if (x < -screenWidth / 10 || x > screenWidth + screenWidth / 10) {
                    if (y > screenHeight - screenHeight / 12) y = screenHeight - screenHeight / 120;
                    else if (y < screenHeight / 120) y = screenHeight / 12;
                    if (x > screenWidth / 2) {
                        esp.DrawFilledCircle(clrAlert, Vec2(screenWidth - screenWidth / 40, y), screenHeight / 20);
                        sprintf(extra, "%0.0fM", response.Players[i].Distance);
                        esp.DrawText(Color(255, 255, 255, 255), extra, Vec2(screenWidth - screenWidth / 40, y + 10), textsize);
                    } else {
                        esp.DrawFilledCircle(clrAlert, Vec2(screenWidth / 40, y), screenHeight / 20);
                        sprintf(extra, "%0.0fM", response.Players[i].Distance);
                        esp.DrawText(Color(255, 255, 255, 255), extra, Vec2(screenWidth / 40, y + 10), textsize);
                    }
                } else if (y < -screenHeight / 10 || y > screenHeight + screenHeight / 10) {
                    if (x > screenWidth - screenWidth / 12) x = screenWidth - screenWidth / 120;
                    else if (x < screenWidth / 120) x = screenWidth / 12;
                    if (y > screenHeight / 2.5) {
                        esp.DrawFilledCircle(clrAlert, Vec2(x, screenHeight - screenHeight / 20), screenHeight / 20);
                        sprintf(extra, "%0.0fM", response.Players[i].Distance);
                        esp.DrawText(Color(255, 255, 255, 255), extra, Vec2(x, screenHeight - screenHeight / 20), textsize);
                    } else {
                        esp.DrawFilledCircle(clrAlert, Vec2(x, screenHeight / 20), screenHeight / 20);
                        sprintf(extra, "%0.0fM", response.Players[i].Distance);
                        esp.DrawText(Color(255, 255, 255, 255), extra, Vec2(x, screenHeight / 20), textsize);
                    }
                }
            }
        } // Player.HeadLocation.z
    } // response.PlayerCount

    // ===== 9. AFFICHER LES ITEMS =====
    for (int i = 0; i < response.ItemsCount; i++) {
        ItemData currentItem = response.Items[i];
        if (currentItem.Location.z != 1.0f) {
            esp.DrawItems(currentItem.ItemName, currentItem.Distance,
                          Vec2(currentItem.Location.x, currentItem.Location.y),
                          screenHeight / 50);
        }
    }

    // ===== 10. AFFICHER LES VÉHICULES =====
    for (int i = 0; i < response.VehicleCount; i++) {
        VehicleData vehicle = response.Vehicles[i];
        if (vehicle.Location.z != 1.0f) {
            esp.DrawVehicles(vehicle.VehicleName, vehicle.Distance,
                             vehicle.Health, vehicle.Fuel,
                             Vec2(vehicle.Location.x, vehicle.Location.y),
                             screenHeight / 47);
        }
    }

    // ===== 11. AFFICHER LES GRENADES =====
    for (int i = 0; i < response.GrenadeCount; i++) {
        GrenadeData grenade = response.Grenade[i];
        if (!isGrenadeWarning || grenade.Location.z == 1.0f) {
            continue;
        }
        const char *grenadeTypeText;
        Color grenadeColor;
        switch (grenade.type) {
            case 1:
                grenadeColor = Color::Red(255);
                grenadeTypeText = "Grenade";
                break;
            case 2:
                grenadeColor = Color::Orange(255);
                grenadeTypeText = "Molotov";
                break;
            case 3:
                grenadeColor = Color::Yellow(255);
                grenadeTypeText = "Stun";
                break;
            default:
                grenadeColor = Color::White(255);
                grenadeTypeText = "Smoke";
        }
        sprintf(extra, "%s (%0.0f m)", grenadeTypeText, grenade.Distance);
        esp.DrawText(grenadeColor, extra, Vec2(grenade.Location.x, grenade.Location.y + (screenHeight / 50)), textsize);
    }
    
    // ===== 12. FPS LIMIT =====
    FPS限制.SetFps(1000);
    FPS限制.AotuFPS();
}

#endif