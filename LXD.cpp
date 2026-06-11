#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_android.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "StrEnc.h"
#include "obfuscate.h"
#include "imgui/imgui_additional.h"
#include "Tools.h"
#include "UE4.h"
#include "ZEUS.h"
#include "FTools/Font.h"
#include "FTools/Iconcpp.h"
#include "FTools/ImguiPP.h"
#include "FTools/Icon.h"
#include "KittyMemory/MemoryPatch.h"
#include "Helper/plthook.h"
#include "Helper/Includes.h"
#include "Helper/Items.h"
#include "Helper/json.hpp"
#include "FoxCheats/ScanEngine.hpp"
#include "Colors.h"
#include "Syscall.h"
#include "SDK.hpp"
#include <stdio.h>
#include <string.h>
using namespace SDK;
using json = nlohmann::ordered_json;
#include <curl/curl.h>
uintptr_t ProcessEvent_Offset;
#include <openssl/rsa.h>
#include <openssl/pem.h>
//=========================================================================//
json items_data;
std::string g_Token, g_Auth;
android_app * g_App = 0;
uintptr_t UE4, g_LocalPlayer = 0, g_LocalController = 0, g_LocalWeapon = 0;

SDK::ASTExtraPlayerCharacter *AlFAS_LocalPlayer = 0;
SDK::ASTExtraPlayerController *AlFAS_LocalController = 0;

static std::string EXP = " ";
static std::string expiredDate = "";
//=========================================================================//
static const char * ranges[] = {"180", "360"};
const char* espTypes[] = { "ESP UI 1", "ESP UI 2", "ESP UI 3", "ESP UI 4" };

static bool Feu;
ImFont* ItSMKOP = nullptr;
bool PeekUp = true;
float SetView = 190.0f;
int languages;
bool UP = false;
bool bot = false;
bool fastchut = true;
bool InfiniteHealth = false;
bool autoMagChange = false;
bool fastchut1 = true;
bool dark56 = false;
bool Phoenix =true;;
bool RLFLY = false;
float ControlSpeed= 0.12f;
float interbal = 0.12;
bool SKYFLY = false;
int selectedESP = 0;
bool ACTIVE_ESP = false;
bool RLHIGHJUMP = false;
bool JUMPFLYV2 = false;
bool RLFLYV2 = false;
bool RoZERRK;
bool initImGui = false , bValid = false;
bool ZOOMV3 = false;
bool XHIT = false;
bool SLOWFLASH = false;
bool RLFLASHV1 = false;
bool RLFLASHV2  = false;
bool RLFLASHV5  = false;
bool RLFLASHV3  = false;
bool RLFLASHV4  = false;
bool show_WindowV4 = false;
bool RLFLYMOD = true;
bool AimButton2 = true;
bool AMMO = false,
mkmk = false,
mkmkk = false,
mkmkkk = false, 
UrlLink = false,
Godviewup = false,
Godviewdown = false,
SLOXCorssHair = false,
FIXSTUCK = false,
SKYSHOT = false,
SKYSHOT1 = false,
SLOXCROSS = false;
static float zt;
bool HighJumpMenu1;
bool OverVerification;
bool OverVerification2;
bool Lineee;
bool Boxx;
bool alert;
bool Visibility;
bool Healthh;
bool Namee;
bool Distancee;
bool TeamIDd;
bool Vehiclee;
bool Weaponn;
bool Infoo;
bool Radarr;
bool Alertt;
bool View;
bool Recoil;
bool IgBot;
bool IgKnock;
bool VisCheck;
bool Aim;
bool Unlock;
bool FastChut = true;
bool MK = false;


#define W2S(w, s) SDK::UGameplayStatics::ProjectWorldToScreen(ZevaController, w, true, s)
class Rect {
public:
    float x;
    float y;
    float width;
    float height;

    Rect() {
        this->x = 0;
        this->y = 0;
        this->width = 0;
        this->height = 0;
    }

    Rect(float x, float y, float width, float height) {
        this->x = x;
        this->y = y;
        this->width = width;
        this->height = height;
    }

    bool operator==(const Rect &src) const {
        return (src.x == this->x && src.y == this->y && src.height == this->height &&
                src.width == this->width);
    }

    bool operator!=(const Rect &src) const {
        return (src.x != this->x && src.y != this->y && src.height != this->height &&
                src.width != this->width);
    }
};


using namespace kFox;



//=========================================================================//
namespace Zeva {
ImVec4 particleColour = ImVec4(1.0f, 0.0f, 0.0f, 1.0f); // Red color (RGBA)
}
struct sRegion {
uintptr_t start, end;
};

std::vector<sRegion> trapRegions;
bool isObjectInvalid(UObject *obj) {
if (!Tools::IsPtrValid(obj)) {
return true;
}

if (!Tools::IsPtrValid(obj->ClassPrivate)) {
return true;
}

if (obj->InternalIndex <= 0) {
return true;
}

if (obj->NamePrivate.ComparisonIndex <= 0) {
return true;
}

if ((uintptr_t)(obj) % sizeof(uintptr_t) != 0x0 && (uintptr_t)(obj) % sizeof(uintptr_t) != 0x4) {
return true;
}

if (std::any_of(trapRegions.begin(), trapRegions.end(), [obj](sRegion region) { return ((uintptr_t) obj) >= region.start && ((uintptr_t) obj) <= region.end; }) ||
std::any_of(trapRegions.begin(), trapRegions.end(), [obj](sRegion region) { return ((uintptr_t) obj->ClassPrivate) >= region.start && ((uintptr_t) obj->ClassPrivate) <= region.end; })) {
return true;
}

return false;
}
ImColor outlinecolor = IM_COL32(0, 0, 0, 255);
#define CREATE_COLOR(r, g, b, a) new float[4]{(float)r, (float)g, (float)b, (float)a};
static float isRed = 0.0f, isGreen = 0.01f, isBlue = 0.0f;
int32_t ToColor(float * col) {
return ImGui::ColorConvertFloat4ToU32( * (ImVec4 *)(col));}
#define SLEEP_TIME 1000LL / 120LL
int screenWidth = -1, glWidth, screenHeight = -1, glHeight;
float density = -1;
int Write_Float(long int addr, float value) {
Tools::WriteAddr((void *) (addr), (void *) &value, 4);
return 0;}
bool WriteAddr(void *addr, void *buffer, size_t length) {
unsigned long page_size = sysconf(_SC_PAGESIZE);
unsigned long size = page_size * sizeof(uintptr_t);
return mprotect((void *) ((uintptr_t) addr - ((uintptr_t) addr % page_size) - page_size), (size_t) size, PROT_EXEC | PROT_READ | PROT_WRITE) == 0 && memcpy(addr, buffer, length) != 0;}
template<typename T>
void Write(uintptr_t addr, T value) {
WriteAddr((void *) addr, &value, sizeof(T));}
std::map<int, bool> Items;
////PAMPA ADITYA POWER//////
#define GEngine_Offset 0x4ccea00
#define GNames_Offset 0x19ee5f4
#define GUObject_Offset 0x4fd8d20
#define GNativeAndroidApp_Offset 0x4cc5f14
#define GetWeaponPropSlot_Offset 0x12dbd50
#define CanvasMap_Offset 0x508c67c
#define GetBonePos_Offset 0xf61158
#define GetBoneName_Offset 0x276c43c
#define GetDistanceTo_Offset 0x25b87dc
#define Object_ClassPrivate 0xC
#define Object_NamePrivate_ComparisonIndex 0x10
#define Class_SuperStruct 0x20
#define FNameEntry_AnsiName 0x8
#define Level_Actors 0x70
#define Canvas_ViewProjectionMatrix 0x200
#define Controller_LineOfSightTo 0x35C
#define World_PersistentLevel 0x20
#define Character_Mesh 0x30C
#define Actor_RootComponent 0x140
#define SceneComponent_ComponentVelocity 0x1a0
#define SceneComponent_RelativeLocation 0x118
#define SceneComponent_RelativeRotation 0x124
#define UAEPlayerController_PlayerKey 0x594
#define UAECharacter_PlayerName 0x5f8
#define UAECharacter_PlayerKey 0x610
#define UAECharacter_TeamID 0x620
#define UAECharacter_bIsAI 0x688
#define STExtraCharacter_Health 0x7a0
#define STExtraCharacter_HealthMax 0x7a4
#define STExtraCharacter_bDead 0x7b8
#define STExtraCharacter_PartHitComponent 0x870
#define STExtraCharacter_CurrentVehicle 0x7c4
#define STExtraCharacter_bIsGunADS 0x874
#define STExtraBaseCharacter_WeaponManagerComponent 0x117c
#define STExtraBaseCharacter_NearDeatchComponent 0xca0
#define STExtraBaseCharacter_bIsWeaponFiring 0xb6c
#define WeaponManagerComponent_CurrentWeaponReplicated 0x454
#define STCharacterNearDeathComp_BreathMax 0xc8
#define STCharacterNearDeathComp_Breath 0xf0
#define STExtraShootWeapon_ShootWeaponComponent 0x7f4
#define STExtraShootWeaponComponent_ShootWeaponEntityComponent 0x100
#define ShootWeaponEntity_BulletFireSpeed 0x340
#define Controller_ControlRotation 0x2e4
#define STExtraVehicleBase_VehicleShapeType 0x3ae
#define STExtraVehicleBase_VehicleCommon 0x588
#define VehicleCommonComponent_HP 0xe8
#define VehicleCommonComponent_HPMax 0xe4
#define VehicleCommonComponent_Fuel 0x100
#define VehicleCommonComponent_FuelMax 0xfc
#define PickUpWrapperActor_DefineID 0x2f0
#define STExtraPlayerController_STExtraBaseCharacter 0x1448
#define PlayerController_PlayerCameraManager 0x330
#define PlayerCameraManager_CameraCache 0x330
#define STExtraWeapon_WeaponEntityComp 0x468
#define WeaponEntity_WeaponID 0xd0
#define STExtraShootWeapon_CurBulletNumInClip 0x7f8
#define STExtraShootWeapon_CurMaxBulletNumInOneClip 0x7fc
#define STExtraGameStateBase_PlayerNum 0x430
#define STExtraGameStateBase_AlivePlayerNum 0x5b4
#define STExtraGameStateBase_AliveTeamNum 0x5b8
#define GameState_ElapsedTime 0x308
#define Player_PlayerController 0x20
#define World_NetDriver 0x24
#define NetDriver_ServerConnection 0x6c
#define STExtraPlayerController_bIsPressingFireBtn 0x1eb8
#define STExtraShootWeaponComponent_OwnerShootWeapon 0x118

enum EAimTarget {
HeadT = 0,
Chest = 1
};
enum EESPUIType {
    ESPUI01 = 0,
    ESPUI02 = 1
};

enum EAimType
{
    Distance = 0,
    Croshhair = 1
};


enum EAimRange {
R_360 = 0,
};
enum EAimTrigger {
None = 0,
Shooting = 1,
Scoping = 2,
Both = 3,
Any = 4
};
namespace Zeva {
static int Tab = 1;
}
struct sConfig {
bool Bypass;
bool Unlock;
struct sPlayerESP {
bool Line;
bool Box;
bool Health;
bool Skeleton;
bool Name;
bool AutoFire ;
bool Distance;
bool TeamID;
bool NoBot;
bool Weapon;
bool Vehicle;
bool GameInfo;
bool linetarget;
bool Grenade;
bool Alert360;
bool DeadBox;
int Cross;
bool AdvAlert;
bool Head;
bool autofire;
bool Lootbox;
bool TeamID2;
bool info;
EESPUIType ESPUIType;
};
sPlayerESP PlayerESP{0};
struct sColorsESP {
float * PVLine;
float * PVILine;
float * BVLine;
float * BVILine;
float * PVBox;
float * PVIBox;
float * BVBox;
float * BVIBox;
float * PVSkeleton;
float * PVISkeleton;
float * BVSkeleton;
float * BVISkeleton;
float * TeamID;
float * Name;
float * Distance;
float * Vehicle;
float * Items;
};
sColorsESP ColorsESP{0};
struct sAimMenu {
bool Enable;
bool IgnoreKnocked = true;
bool IgnoreBot = true;
bool AutoFire;
float FOVSize;
bool SKYFLY;
bool SKYUP;
bool AimButton;
EAimType Type;
EAimTarget Target;
EAimRange Range;
EAimTrigger Trigger;
bool DOWE;
bool DOWES;
bool STABLE;
bool FLY_MENU;
bool VisCheck;
bool Prediction;
};
sAimMenu AimMenu{0};
sAimMenu SilentAim{0};
sAimMenu AimBot{0};
};
sConfig Config {0};
struct sPatches { 
MemoryPatch
recoil,
shake,
cross,
sky10,
sky1,
sky2,
sky3,
sky4,
sky5,
sky6,
sky7,
sky8,
sky9,
nofog,
blacksky,
desert,
carjmp,
carspd,
skyup,
skydown,
skystable,
grass,
night,
ipad,
rainbowxhit2, 
rainbowxhit1,
wshoot,
sharmajiiii,
wshoot1,
wshoot2,
wshoot3,
wshoot4,
wshoot5,
wshoot6,
wshoot7,
wshoot8,
wshoot9,
wshoot10,
flash01,
flash02,
flash03,
flash04,
flash05,
flash06,
flash07,
flash08,
flash09,
flash10,
flash11,
flash12,
flash13,
lulliflash1,
lulliflash2,
lulliflash3,
lulliflash4,
lulliflash5,
lulliflash6,
lulliflash7,
lulliflash8,
lulliflash9,
lulliflash10,
SLOX,
noshake, noshake1, noshake2, noshake3, noshake4, noshake5, noshake6, noshake7, noshake8, noshake9,
norecoil,
Hooktdmaster;
};
sPatches Patches;


bool isObjectInvalids(SDK::UObject *obj) {
if (!Tools::IsPtrValid(obj)) {
return true;}
if (!Tools::IsPtrValid(obj->ClassPrivate)) {
return true;}
if (obj->InternalIndex <= 0) {
return true;}
if (obj->NamePrivate.ComparisonIndex <= 0) {
return true;}
if ((uintptr_t)(obj) % sizeof(uintptr_t) != 0x0 && (uintptr_t)(obj) % sizeof(uintptr_t) != 0x4) {
return true;}
if (std::any_of(trapRegions.begin(), trapRegions.end(), [obj](sRegion region) { return ((uintptr_t) obj) >= region.start && ((uintptr_t) obj) <= region.end; }) ||
std::any_of(trapRegions.begin(), trapRegions.end(), [obj](sRegion region) { return ((uintptr_t) obj->ClassPrivate) >= region.start && ((uintptr_t) obj->ClassPrivate) <= region.end; })) {
return true;}
return false;}
static SDK::UEngine *GEngine = 0;
SDK::UWorld *GetsWorld() {
while (!GEngine) {
GEngine = SDK::UObject::FindObject<SDK::UEngine>("UAEGameEngine Transient.UAEGameEngine_1");
sleep(1);}
if (GEngine) {
auto ViewPort = GEngine->GameViewport;
if (ViewPort) {
return ViewPort->World;}}
return 0;}
SDK::TNameEntryArray *GGetGNames(){
return ((SDK::TNameEntryArray *(*)()) (UE4 + GNames_Offset))();}
std::vector<SDK::AActor *> Zeva_Actors() {
auto Worlds = GetsWorld();
if (!Worlds)
return std::vector<SDK::AActor *>();
auto PersistentLevell = Worlds->PersistentLevel;
if (!PersistentLevell)
return std::vector<SDK::AActor *>();
auto ALFAS = *(SDK::TArray<SDK::AActor *> *)((uintptr_t) PersistentLevell + Level_Actors);
std::vector<SDK::AActor *> actorss;
for (int i = 0; i < ALFAS.Num(); i++) {
auto ALFAS_xD = ALFAS[i];
if (ALFAS_xD) {
actorss.push_back(ALFAS_xD);}}
return actorss;}
std::string getObjectPath(SDK::UObject *Object) {
std::string s;
for (auto super = Object->ClassPrivate; super; super = (SDK::UClass *) super->SuperStruct) {
if (!s.empty())
s += ".";
s += super->NamePrivate.GetName();}
return s;}
const char *getStringName(SDK::UObject *Object) {
std::string s;
for (auto super = Object->ClassPrivate; super; super = (SDK::UClass *) super->SuperStruct) {
if (!s.empty())
s += ".";
s += super->GetName();}
return s.c_str();}
template<class T>
void GetAllActors(std::vector<T *> &Actors) {
SDK::UGameplayStatics *gGameplayStatics = (SDK::UGameplayStatics *) gGameplayStatics->StaticClass();
auto GWorldvip = GetsWorld();
if (GWorldvip) {
SDK::TArray<SDK::AActor *> Actors2;
gGameplayStatics->GetAllActorsOfClass((SDK::UObject *) GWorldvip, T::StaticClass(), &Actors2);
for (int i = 0; i < Actors2.Num(); i++) {
Actors.push_back((T *) Actors2[i]);}}}


uintptr_t getGWorld() {
return (* (uintptr_t *)(UE4 + GEngine_Offset));}
std::vector<uintptr_t> getActors() {
auto World = getGWorld();
if (!World)
return {};
uintptr_t PersistentLevel = * (uintptr_t *)(World + World_PersistentLevel);
if (!PersistentLevel)
return {};
auto Actors = * (uintptr_t *)(PersistentLevel + Level_Actors);
auto ActorsCount = * (int *)(PersistentLevel + Level_Actors + sizeof(uintptr_t));
std::vector<uintptr_t> result;
for (int i = 0; i < ActorsCount; i++) {
auto Actor = * (uintptr_t *)(Actors + (i * sizeof(uintptr_t)));
if (Actor)
result.push_back(Actor);}
return result;}
std::string getObjectName(uintptr_t addr) {
std::string result;
int Index = * (int *)(addr + Object_NamePrivate_ComparisonIndex);
static std::map<int, std::string> cache;
if (cache.find(Index) != cache.end()) {
return cache[Index];}
uintptr_t GNames = ((uintptr_t ( *)())(UE4 + GNames_Offset))();
if (GNames) {
uintptr_t Chunk = * (uintptr_t *)(GNames + (Index / 0x4000) * sizeof(uintptr_t));
uintptr_t WithinChunk = * (uintptr_t *)(Chunk + (Index % 0x4000) * sizeof(uintptr_t));
char AnsiName[1024] {0};
memcpy(AnsiName, (void *)(WithinChunk + FNameEntry_AnsiName), sizeof(AnsiName));
result = AnsiName;
cache[Index] = result;}
return result;}
bool isObjectA(uintptr_t addr, const char * name) {
uintptr_t ClassPrivate = * (uintptr_t *)(addr + Object_ClassPrivate);
if (ClassPrivate) {
if (getObjectName(ClassPrivate) == name)
return true;
auto Child = * (uintptr_t *)(ClassPrivate + Class_SuperStruct);
while (Child) {
if (getObjectName(Child) == name)
return true;
Child = * (uintptr_t *)(Child + Class_SuperStruct);}}
return false;}
bool isObjectPlayer(uintptr_t addr) {
return isObjectA(addr, "STExtraPlayerCharacter");}
bool isObjectGame(uintptr_t addr) {
    return isObjectA(addr, "STExtraGameStateBase");
}
bool isObjectVehicle(uintptr_t addr) {
return isObjectA(addr, "STExtraVehicleBase");}
bool isObjectPickUp(uintptr_t addr) {
return isObjectA(addr, "PickUpWrapperActor");}
bool isObjectGrenade(uintptr_t addr) {
return isObjectA(addr, "BP_Grenade_Shoulei_C") || isObjectA(addr, "BP_Grenade_Burn_C");}
bool isObjectDeadBox(uintptr_t addr) {
return isObjectA(addr, "PickUpListWrapperActor");}
Vector3 WorldToScreen(Vector3 pos) {
Vector3 resultPos = {0, 0, 0};
auto canvasMap = * (uintptr_t *)(UE4 + CanvasMap_Offset);
if (canvasMap) {
auto Canvas = * (uintptr_t *)(canvasMap + (0x8 * 3) + 0x8);
if (Canvas) {
Matrix viewMatrix = * (Matrix *)(Canvas + Canvas_ViewProjectionMatrix);
float screenW = (viewMatrix.M[0][3] * pos.X) + (viewMatrix.M[1][3] * pos.Y) + (viewMatrix.M[2][3] * pos.Z + viewMatrix.M[3][3]);
resultPos.Z = screenW;
float screenY = (viewMatrix.M[0][1] * pos.X) + (viewMatrix.M[1][1] * pos.Y) + (viewMatrix.M[2][1] * pos.Z + viewMatrix.M[3][1]);
float screenX = (viewMatrix.M[0][0] * pos.X) + (viewMatrix.M[1][0] * pos.Y) + (viewMatrix.M[2][0] * pos.Z + viewMatrix.M[3][0]);
resultPos.Y = ((float) glHeight / 2) - ((float) glHeight / 2) * screenY / screenW;
resultPos.X = ((float) glWidth / 2) + ((float) glWidth / 2) * screenX / screenW;}}
return resultPos;}
Vector3 GetBonePos(uintptr_t Actor, int Idx) {
auto GetBonePos = (Vector3( *)(uintptr_t, uint64_t))(UE4 + GetBonePos_Offset);
auto GetBoneName = (uint64_t * ( *)(uint64_t *, uintptr_t, int))(UE4 + GetBoneName_Offset); //correct
auto Mesh = * (uintptr_t *)(Actor + Character_Mesh);
if (Mesh) {
uint64_t BoneName;
GetBoneName(&BoneName, Mesh, Idx);
return GetBonePos(Actor, BoneName);}
return {0, 0, 0};}
bool IsLineOfSightTo(uintptr_t Actor) {
auto LineOfSightTo = (bool( *)(uintptr_t, uintptr_t, Vector3, bool))( * (uintptr_t *)( * (uintptr_t *)(g_LocalController) + Controller_LineOfSightTo));
return LineOfSightTo(g_LocalController, Actor, { 0, 0, 0 }, 0);}
MinimalViewInfo GetPOV() {
if (g_LocalController) {
auto PlayerCameraManager = * (uintptr_t *)(g_LocalController + PlayerController_PlayerCameraManager);
if (PlayerCameraManager) {
CameraCacheEntry CameraCache = * (CameraCacheEntry *)(PlayerCameraManager + PlayerCameraManager_CameraCache);
return CameraCache.POV;}}
return {};}
std::string GetVehicleName(uint8_t type) {
switch (type) {
case 1: return "Bike"; break;
case 2: return "Trike"; break;
case 3: return "Dacia"; break;
case 7: return "Buggy"; break;
case 8:
case 9:
case 10:
case 13: return "UAZ"; break;
case 11: return "PG-117"; break;
case 14:
case 15: return "Mirado"; break;
case 17: return "Scooter"; break;
case 19: return "Tukshai"; break;
default:
return "Vehicle";}
return "";}


// 🔵 Reduced Glow / Slim Blue Aura
// 🌈 Rainbow tapered glow line (Fast Moving)
void AnimatedTaperedGlowRainbowLine(float maxThickness = 4.0f, float minThickness = 0.8f, float padding = 6.0f)
{
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 p1 = ImGui::GetCursorScreenPos();
    ImVec2 p2 = ImVec2(p1.x + ImGui::GetContentRegionAvail().x, p1.y);

    float time = (float)ImGui::GetTime();

    // ⚡ Faster wave + faster rainbow shift
    float wave = sinf(time * 35.0f) * 0.5f + 0.5f;   // was *20.0f → now *35.0f
    float rainbowSpeed = 1.2f;                       // was 0.5f → now faster

    int segments = 220; // smoother motion (more segments)
    int glowLayers = 3;

    auto HSVtoU32 = [](float h, float s, float v, int alpha = 255) -> ImU32 {
        float r, g, b;
        ImGui::ColorConvertHSVtoRGB(h, s, v, r, g, b);
        return IM_COL32((int)(r * 255), (int)(g * 255), (int)(b * 255), alpha);
    };

    // 🔵 Outer glow aura draw
    for (int g = glowLayers; g > 0; g--)
    {
        float glowFactor = (float)g / (float)glowLayers;

        for (int i = 0; i < segments; i++)
        {
            float t1 = (float)i / (float)segments;
            float t2 = (float)(i + 1) / (float)segments;

            ImVec2 a = ImVec2(ImLerp(p1.x, p2.x, t1), p1.y);
            ImVec2 b = ImVec2(ImLerp(p1.x, p2.x, t2), p1.y);

            float mid = 0.5f;
            float d1 = 1.0f - fabsf(t1 - mid) * 2.0f;
            float d2 = 1.0f - fabsf(t2 - mid) * 2.0f;

            float thick1 = ImLerp(minThickness, maxThickness, d1) * (1.0f + glowFactor * 1.3f);
            float thick2 = ImLerp(minThickness, maxThickness, d2) * (1.0f + glowFactor * 1.3f);

            ImU32 col1 = HSVtoU32(t1, 1.0f, 1.0f, 70 + (int)(100 * wave));
            ImU32 col2 = HSVtoU32(t2, 1.0f, 1.0f, 70 + (int)(100 * wave));

            drawList->AddLine(a, b,
                ImGui::GetColorU32(ImLerp(ImGui::ColorConvertU32ToFloat4(col1),
                                          ImGui::ColorConvertU32ToFloat4(col2), 0.5f)),
                (thick1 + thick2) * 0.5f);
        }
    }

    // 🌈 Main sharp tapered rainbow line
    for (int i = 0; i < segments; i++)
    {
        float t1 = (float)i / (float)segments;
        float t2 = (float)(i + 1) / (float)segments;

        ImVec2 a = ImVec2(ImLerp(p1.x, p2.x, t1), p1.y);
        ImVec2 b = ImVec2(ImLerp(p1.x, p2.x, t2), p1.y);

        float mid = 0.5f;
        float d1 = 1.0f - fabsf(t1 - mid) * 2.0f;
        float d2 = 1.0f - fabsf(t2 - mid) * 2.0f;

        float thick1 = ImLerp(minThickness, maxThickness, d1);
        float thick2 = ImLerp(minThickness, maxThickness, d2);

        ImU32 col1 = HSVtoU32(fmodf(t1 + time * rainbowSpeed, 1.0f), 1.0f, 1.0f);
        ImU32 col2 = HSVtoU32(fmodf(t2 + time * rainbowSpeed, 1.0f), 1.0f, 1.0f);

        drawList->AddLine(a, b,
            ImGui::GetColorU32(ImLerp(ImGui::ColorConvertU32ToFloat4(col1),
                                      ImGui::ColorConvertU32ToFloat4(col2), 0.5f)),
            (thick1 + thick2) * 0.5f);
    }

    ImGui::Dummy(ImVec2(0.0f, padding));
}

float GetDistanceTo(uintptr_t Actor) {
auto GetDistanceTo = (float( *)(uintptr_t, uintptr_t))(UE4 + GetDistanceTo_Offset);
return GetDistanceTo(Actor, g_LocalPlayer);}

auto GetTargetByCrossDist() {
    ASTExtraPlayerCharacter *result = 0;
    float max = std::numeric_limits<float>::infinity();
auto ALFAS = Zeva_Actors();
    auto ZevaPlayer = AlFAS_LocalPlayer;
    auto ZevaController = AlFAS_LocalController;
    FVector ViewPosY{0, 0, 0};
    if (ZevaPlayer)
    {
        ViewPosY = ZevaPlayer->GetBonePos("Head");
        ViewPosY.Z += 10.f;
    }



    if (ZevaPlayer) {
        for (int i = 0; i < ALFAS.size(); i++) {
        auto ALFAS_xD = ALFAS[i];
          //  auto Actor = Actors[i];
            if (isObjectInvalids(ALFAS_xD))
            continue;

            if (ALFAS_xD->IsA(ASTExtraPlayerCharacter::StaticClass())) {

                auto Player = (ASTExtraPlayerCharacter *) ALFAS_xD;
                float Distance = ZevaPlayer->GetDistanceTo(Player) / 100.0f;
                if (Distance > 500.0f)
                continue;
                if (Player->PlayerKey == ZevaPlayer->PlayerKey)
                continue;

                auto player = (ASTExtraPlayerCharacter *)ALFAS_xD;
                auto Target = (ASTExtraPlayerCharacter *) ALFAS_xD;
                float dist = ZevaPlayer->GetDistanceTo(Target) / 100.0f;
                if (dist > 500)
                continue;

                if (Player->TeamID == ZevaPlayer->TeamID)
                continue;

                if (Player->bDead)
                continue;


                if (Config.AimBot.IgnoreKnocked)
                {
                    if (Player->Health == 0.0f)
                    continue;
                }


                if (Config.AimBot.IgnoreBot)
                {
                    if (Player->bIsAI)
                    continue;
                }

                if (!ZevaController->LineOfSightTo(Player, ViewPosY, true))
                continue;

                float Dist = ZevaPlayer->GetDistanceTo(Player);
                if (dist < max) {
                    max = dist;
                    result = Player;
                }
            }
        }
    }

    return result;
}

FRotator ToRotator(FVector local, FVector target){
    FVector rotation = UKismetMathLibrary::Subtract_VectorVector(local, target);
    float hyp = sqrt(rotation.X * rotation.X + rotation.Y * rotation.Y);
    FRotator newViewAngle = {0};
    newViewAngle.Pitch = -atan(rotation.Z / hyp) * (180.f / (float)3.14159265358979323846);
    newViewAngle.Yaw = atan(rotation.Y / rotation.X) * (180.f / (float)3.14159265358979323846);
    newViewAngle.Roll = (float)0.f;
    if (rotation.X >= 0.f)
    newViewAngle.Yaw += 180.0f;
    return newViewAngle;
}

FVector CalculateWeaponMuzzlePosition(const FVector& weaponLocation, const FRotator& weaponRotation, float weaponBodyLength) {    
    float radPitch = weaponRotation.Pitch * (3.14159265358979323846 / 180.0f);
    float radYaw = weaponRotation.Yaw * (3.14159265358979323846 / 180.0f);        
    float forwardX = std::cos(radPitch) * std::cos(radYaw);
    float forwardY = std::cos(radPitch) * std::sin(radYaw);
    float forwardZ = std::sin(radPitch);    
    
    FVector muzzlePosition = {
        weaponLocation.X + forwardX * weaponBodyLength,
        weaponLocation.Y + forwardY * weaponBodyLength,
        weaponLocation.Z + forwardZ * weaponBodyLength
    };
    
    return muzzlePosition;
}

auto GetTargetByDistance(){
    ASTExtraPlayerCharacter *result = 0;
    float max = std::numeric_limits<float>::infinity();
    
    auto ZevaPlayer = AlFAS_LocalPlayer;
    auto ZevaController = AlFAS_LocalController;
   auto ALFAS = Zeva_Actors();
    
    FVector ViewPosY{0, 0, 0};
    if (ZevaPlayer)
    {
        ViewPosY = ZevaPlayer->GetBonePos("Head");
        ViewPosY.Z += 10.f;
    }    
    if (ZevaPlayer)
    {
        for (int i = 0; i < ALFAS.size(); i++)
        {
        
        auto ALFAS_xD = ALFAS[i];
          //  auto Actor = Actors[i];
            if (isObjectInvalids(ALFAS_xD))
            continue;            
            if (ALFAS_xD->IsA(ASTExtraPlayerCharacter::StaticClass()))
            {
                auto Player = (ASTExtraPlayerCharacter *)ALFAS_xD;                
                if (Player->PlayerKey == ZevaPlayer->PlayerKey)
                continue;                
                if (Player->TeamID == ZevaPlayer->TeamID)
                continue;                
                if (Player->bDead)
                continue;                
                if (Config.AimBot.IgnoreBot) {
                    if (Player->bIsAI)
                    continue;
                }
                                
                if (Config.AimBot.VisCheck) {                    
                    auto CurrentWeaponReplicated = (ASTExtraShootWeapon*)AlFAS_LocalPlayer->WeaponManagerComponent->CurrentWeaponReplicated;                    
                    if (CurrentWeaponReplicated) {                        
                        FVector weaponlocation = CurrentWeaponReplicated->K2_GetActorLocation();                        
                        FRotator weaponRotation = CurrentWeaponReplicated->K2_GetActorRotation();                       
                        float weaponBodyLength = CurrentWeaponReplicated->GetWeaponBodyLength();                        
                        FVector muzzlePosition = CalculateWeaponMuzzlePosition(weaponlocation, weaponRotation, weaponBodyLength / 1.9);                        
                        if (!ZevaController->LineOfSightTo(Player, muzzlePosition, true))
                        continue;                        
                    }
                }
                
                if (Config.AimBot.IgnoreKnocked) {
                    if (Player->Health == 0.0f)
                    continue;
                }                
                float dist = AlFAS_LocalPlayer->GetDistanceTo(Player);
                if (dist < max)
                {
                    max = dist;
                    result = Player;
                }
            }
        }
    }
    return result;
}

ASTExtraPlayerCharacter *GetTargetForAim() {
    if (Config.AimMenu.Type == EAimType::Distance) {
        return GetTargetByDistance();
    } else if (Config.AimMenu.Type == EAimType::Croshhair) {
        return GetTargetByCrossDist();
    }
    return 0;
}

void (*orig_shoot_event)(USTExtraShootWeaponComponent *thiz, FVector start, FRotator rot, void *unk1, int unk2) = 0;
void shoot_event(USTExtraShootWeaponComponent *thiz, FVector start, FRotator rot, ASTExtraShootWeapon *weapon, int unk1) {
 if (Config.SilentAim.Enable){
        ASTExtraPlayerCharacter *Target = GetTargetByDistance();
        if (Target) {
            FVector targetAimPos = Target->GetBonePos("Head");
            targetAimPos.Z -= -25.0f;
            FRotator sex = ToRotator(start, targetAimPos);
            return orig_shoot_event(thiz, targetAimPos, sex, weapon, unk1);
        }
    }
    return orig_shoot_event(thiz, start, rot, weapon, unk1);
}

    
  Vector3 (*oCalcShootTargetLocByStartAndRot)(void *pObj, Vector3 Start, FRotator ShootRot, void *OutHitResult) = nullptr;

Vector3 CalcShootTargetLocByStartAndRot(void *pObj, Vector3 Start, FRotator ShootRot, void *OutHitResult)
{
    if (AlFAS_LocalPlayer && AlFAS_LocalController)
    {
        auto WeaponManager = AlFAS_LocalPlayer->WeaponManagerComponent;
        if (WeaponManager && WeaponManager->CurrentWeaponReplicated)
        {
            auto Target = GetTargetByDistance();
            if (Target && (AlFAS_LocalPlayer->bIsGunADS || AlFAS_LocalPlayer->bIsWeaponFiring))
            {
if(FastChut) {
if (AlFAS_LocalPlayer) {
auto ShootWeaponEntityComponent = * (uintptr_t *)((uintptr_t)pObj + 0x100);
if (ShootWeaponEntityComponent) {
*(float *) ((uintptr_t)ShootWeaponEntityComponent + 0x364) = interbal;}}
}
                SDK::FVector targetBone = Target->GetBonePos("Head");

                SDK::FVector startPos;
                startPos.X = Start.X;
                startPos.Y = Start.Y;
                startPos.Z = Start.Z;

                SDK::FVector direction;
                direction.X = targetBone.X - startPos.X;
                direction.Y = targetBone.Y - startPos.Y;
                direction.Z = targetBone.Z - startPos.Z;

                ShootRot = SDK::USTExtraBlueprintFunctionLibrary::Vector2Rotator(direction);
            }
        }
    }

    return oCalcShootTargetLocByStartAndRot(pObj, Start, ShootRot, OutHitResult);
}

bool AutoFireOff2 = false;
bool AutoFire2;
bool AutoFireOff = false;
bool AutoFire;
void StopFire(uintptr_t OwnerShootWeapon) {
auto StopFire = *(void (**)(uintptr_t, uint8_t))(*(uintptr_t *)OwnerShootWeapon + 0x408);
 return StopFire(OwnerShootWeapon, 0);}
void OnPressFire() {
auto OnPressFire = (void (*)(uintptr_t))(UE4 + 0xFEB308);
return OnPressFire(g_LocalController);}
void OnReleaseFire() {
auto OnReleaseFire = (void (*)(uintptr_t))(UE4 + 0xFEB37C);
return OnReleaseFire(g_LocalController);}
void ALFAS_HUD(AHUD *HUD, int ScreenWidth, int ScreenHeight){
if (AutoFire2){
        if ((AlFAS_LocalPlayer && AlFAS_LocalPlayer->RootComponent) && AlFAS_LocalController)
        {
            ASTExtraPlayerCharacter *Target;
            Target = GetTargetForAim();
            auto WeaponManagerComponent = AlFAS_LocalPlayer->WeaponManagerComponent;
            if (WeaponManagerComponent)
            {
                auto propSlot = WeaponManagerComponent->GetCurrentUsingPropSlot();
                if ((int)propSlot.GetValue() >= 1 && (int)propSlot.GetValue() <= 3)
                {
                    if (AutoFireOff2)
                    {
                        AlFAS_LocalController->OnReleaseFire();
                    }
                    if (Target && Target->RootComponent)
                    {
                        AlFAS_LocalController->OnPressFire();
                    }
                    else
                    {
                        AutoFireOff2 = true;
                    }
                }
            }
        }
    }
    else
    {
        AutoFireOff2 = true;
    }


UCanvas *Canvas = HUD->Canvas;
SDK::ASTExtraShootWeapon *localWeapon = 0;
if (Canvas){
uintptr_t GameWorld = getGWorld();
if (GameWorld) {
 uintptr_t NetDriver = * (uintptr_t *)(GameWorld + World_NetDriver);
 if (NetDriver) {
 uintptr_t ServerConnection = * (uintptr_t *)(NetDriver + NetDriver_ServerConnection);
 if (ServerConnection) {
g_LocalController = * (uintptr_t *)(ServerConnection + Player_PlayerController); }}}
if (g_LocalController) {
 auto Actors = getActors();
 for (auto Actor : Actors) {
 if (!isObjectPlayer(Actor))
continue;
 if ( * (uint32_t *)(Actor + UAECharacter_PlayerKey) == * (uint32_t *)(g_LocalController + UAEPlayerController_PlayerKey)) {
g_LocalPlayer = Actor;
break; } }

if (AlFAS_LocalPlayer) {
auto WeaponManagerComponent = AlFAS_LocalPlayer->WeaponManagerComponent;
if (WeaponManagerComponent){
auto CurrentWeaponReplicated = (SDK::ASTExtraShootWeapon *)WeaponManagerComponent->CurrentWeaponReplicated;
if (CurrentWeaponReplicated){
localWeapon = CurrentWeaponReplicated;        
if (localWeapon) {    
auto ShootWeaponComponent = CurrentWeaponReplicated->ShootWeaponComponent;
if (ShootWeaponComponent) {
SDK::UShootWeaponEntity *ShootWeaponEntityComponent = ShootWeaponComponent->ShootWeaponEntityComponent;
if (ShootWeaponEntityComponent) {}}
if (AMMO && AlFAS_LocalPlayer && AlFAS_LocalPlayer->WeaponManagerComponent && AlFAS_LocalController) 
{
    if (AlFAS_LocalController->BackpackComponent) 
    {
        auto currentWeapon = (SDK::ASTExtraShootWeapon*)AlFAS_LocalPlayer->WeaponManagerComponent->CurrentWeaponReplicated;
        if (currentWeapon && currentWeapon->ShootWeaponEntityComp) 
        {
            static auto lastUseTime = std::chrono::steady_clock::now();
            auto currentTime = std::chrono::steady_clock::now();
            
            if (std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastUseTime).count() > 500)
            {
                SDK::UBackpackUtils* utils = (SDK::UBackpackUtils*)SDK::UBackpackUtils::StaticClass();
                if (utils) 
                {
                    try {
                        
                        SDK::TArray<SDK::FBattleItemData> items = utils->GetAllItemsInBackpack(AlFAS_LocalController->BackpackComponent, 1);
                         
                        for (int i = 0; i < items.Num(); i++) 
                        {
                            const SDK::FBattleItemData& item = items[i];
                            
                            
                            if (item.DefineID.TypeSpecificID == 204013 || item.DefineID.TypeSpecificID == 204011) 
                            {
                                if (AlFAS_LocalController && AlFAS_LocalController->BackpackComponent) 
                                {
                                  
                                    AlFAS_LocalController->ServerUseItem(
                                        item.DefineID, 
                                        SDK::FBattleItemUseTarget(), 
                                        (SDK::EBattleItemUseReason)0
                                    );
                                                                       
                                    lastUseTime = currentTime;
                                    break; 
                                }
                            }
                        }
                    } 
                    catch (...) {
                        
                    }
                }
            }
        }
    }
}
}
}
}
}

if (g_LocalPlayer) {

if (isFeatureEnabled) {
    // كود الفحص الحامي من الكراش
    if (localPlayerPtr != nullptr && *localPlayerPtr != 0) {
        // هنا يتم تشغيل الميزة بأمان
    }
}

    if (ANTICRASH) {
        // فحص ثلاثي للتأكد من صحة المؤشرات الأساسية للعبة قبل معالجة الإطارات
        if (ALONE_PATEL144HZ_LocalPlayer && ALONE_PATEL144HZ_LocalController) {
            auto WORLD = g_LocalPlayer ? g_LocalPlayer->GetWorld() : nullptr;
            if (!WORLD || !WORLD->PersistentLevel) {
                ANTICRASH = false; // إيقاف الفحص مؤقتاً إذا كانت البيئة غير جاهزة لمنع الـ Crash
            }
        }
    }


// كود الفحص الثلاثي لمنع الخروج التلقائي والانتي كراش (ANTICRASH) المحدث والمصحح
    if (Anticrocc) {
        if (ALONE_PATEL144HZ_LocalPlayer && ALONE_PATEL144HZ_LocalController) {
            // جلب الـ World عبر أوفست المحرك مباشرة للتأكد من استقراره
            auto WORLD = *(uintptr_t*)((uintptr_t)ALONE_PATEL144HZ_LocalPlayer + 0x11c); // أوفست الـ World الافتراضي للمحرك
            if (!WORLD) {
                ANTICRASH = false; 
            }
        }
    }

if (Damage){
uintptr_t Mesh = *(uintptr_t *)((uintptr_t)localPlayer + 0x388);
if (Mesh != 0) {
uintptr_t Skeletal = *(uintptr_t *)(Mesh + 0x704);
if (Skeletal != 0) {
uintptr_t Asset = *(uintptr_t *)(Skeletal + 0xf0);
if (Asset != 0) {
uintptr_t ArraySkeletal = *(uintptr_t *)(Asset + 0x28);
if (ArraySkeletal != 0) {
uintptr_t SkeletalBodySetup = *(uintptr_t *)(ArraySkeletal + sizeof(uintptr_t) * 14);
if (SkeletalBodySetup != 0) {
uintptr_t BoxElems = *(uintptr_t *)(SkeletalBodySetup + 0x28);
if (BoxElems != 0) {
*(float *)(BoxElems + 0x78) = 99250.0f;
*(float *)(BoxElems + 0x7c) = 29970.0f;
  *(float *)(BoxElems + 0x80) = 29990.0f;
}}}}}}}

if(MagicBullet){
   uintptr_t JAGGA = *(uintptr_t *)((uintptr_t)g_LocalPlayer + 0x30c);
      if (JAGGA){
          uintptr_t Skeletal = *(uintptr_t *)(JAGGA + 0x51c);
      if (Skeletal) {
           uintptr_t Asset = *(uintptr_t *)(Skeletal + 0xb8);
        if (Asset) {
            uintptr_t ArrayOfsset = *(uintptr_t *)(Asset + 0x28);
            if (ArrayOfsset) {
                uintptr_t entity = *(uintptr_t *)(ArrayOfsset + sizeof(uintptr_t) * 14);
                if (entity)  {
                    uintptr_t JAGGA_MOD = *(uintptr_t *)(entity + 0xc);
                    if (JAGGA_MOD )  {
                        *(float *)(JAGGA_MOD + 0x78) = 1000.0f;
                        *(float *)(JAGGA_MOD + 0x7c) = 1000.0f; //JAGGA OP 
                        *(float *)(JAGGA_MOD + 0x80) = 1000.0f;
      }
                    }
                }
            }
        }
    }
}

auto infinity = std::numeric_limits<float>::infinity();
 auto WeaponManagerComponent = *(uintptr_t *) (g_LocalPlayer + 0x117c);
 if (AutoFire) {
if ((g_LocalPlayer && *(uintptr_t *) (g_LocalPlayer + 0x140)) && g_LocalController){
auto Target = GetTargetForAim();
auto WeaponManagerComponent = *(uintptr_t *) (g_LocalPlayer + 0x117c);
if (WeaponManagerComponent){
 auto propSlot = (uint8_t( *)(uintptr_t))(UE4 + 0x12dbd50);
 if (propSlot(WeaponManagerComponent) >= 1 && propSlot(WeaponManagerComponent) <= 3) {
if (AutoFireOff){
OnReleaseFire();}
if (Target && *(uintptr_t *) (Target + 0x140)){
 OnPressFire();}
else{
 AutoFireOff = true;}}}}}
else{
AutoFireOff = true;}}}}}
int OpenURL(const char* url){
JavaVM* java_vm = g_App->activity->vm;
JNIEnv* java_env = NULL;
jint jni_return = java_vm->GetEnv((void**)&java_env, JNI_VERSION_1_6);
if (jni_return == JNI_ERR)
 return -1;
jni_return = java_vm->AttachCurrentThread(&java_env, NULL);
if (jni_return != JNI_OK)
 return -2;
jclass native_activity_clazz = java_env->GetObjectClass(g_App->activity->clazz);
if (native_activity_clazz == NULL)
 return -3;
jmethodID method_id = java_env->GetMethodID(native_activity_clazz, "AndroidThunkJava_LaunchURL", "(Ljava/lang/String;)V");
if (method_id == NULL)
 return -4;
jstring retStr = java_env->NewStringUTF(url);
java_env->CallVoidMethod(g_App->activity->clazz, method_id, retStr);
jni_return = java_vm->DetachCurrentThread();
if (jni_return != JNI_OK)
 return -5;
return 0;}
void DrawText(ImDrawList *draw, const std::string &text, const Vector2 &position, ImU32 color, float fontSize)
{
    draw->AddText(NULL, fontSize, {position.X, position.Y}, color, text.c_str());
}
void DrawTextWithBorder(ImDrawList *draw, const std::string &text, const Vector2 &position, ImU32 textColor, ImU32 borderColor, float fontSize)
{
    float borderSize = 1.0f;

    for (int x = -1; x <= 1; ++x)
    {
for (int y = -1; y <= 1; ++y)
{
    if (x == 0 && y == 0)
continue;

    DrawText(draw, text, {position.X + x * borderSize, position.Y + y * borderSize}, borderColor, fontSize);
}
    }
    DrawText(draw, text, position, textColor, fontSize);
}

bool (*orig_GetUnlimitedAmmo)(int* miri);
bool hk_GetUnlimitedAmmo(int* miri) {
    if(AMMO){
      return true;
    }
    return orig_GetUnlimitedAmmo(miri);
}

#include "imgui/stb_image.h"
#define STB_IMAGE_IMPLEMENTATION
#include "IMAGE/Logo.h"
#include "IMAGE/Bot_off.h"
#include "IMAGE/Bot_on.h"
#include "IMAGE/Enemy_off.h"
#include "IMAGE/Enemy_on.h"

    struct TextureInfo { ImTextureID textureId; int x; int y; int w; int h; };
    void DrawImage(int x, int y, int w, int h, ImTextureID Texture) {
    ImGui::GetForegroundDrawList()->AddImage(Texture, ImVec2(x, y), ImVec2(x + w, y + h));}


    
    
//===========| 𝗜𝗠𝗔𝗚𝗘 𝗙𝗥𝗢𝗠 𝗦𝗧𝗢𝗥𝗔𝗚𝗘 
    
    
    static TextureInfo textureInfo;
    TextureInfo createTexture(char *ImagePath) {
    int w, h, n;
    stbi_uc *data = stbi_load(ImagePath, &w, &h, &n, 0);
    GLuint texture;
    glGenTextures(1, &texture);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    if (n == 3) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    } else {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    }stbi_image_free(data);
    textureInfo.textureId = reinterpret_cast<ImTextureID>((GLuint *) texture);
    textureInfo.w = w;
    textureInfo.h = h;
    return textureInfo;}

//===========| 𝗜𝗠𝗔𝗚𝗘 𝗙𝗥𝗢𝗠 𝗕𝗬𝗧𝗘 𝗔𝗥𝗥𝗔𝗬
    
    TextureInfo CreateTexture(const unsigned char* buf, int len) {
    TextureInfo image;
    unsigned char* image_data = stbi_load_from_memory(buf, len, &image.w, &image.h, NULL, 0);
    if (image_data == NULL) {perror("File does not exist");}
    GLuint image_texture;
    glGenTextures(1, &image_texture);
    glBindTexture(GL_TEXTURE_2D, image_texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    #if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    #endif
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.w, image.h, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
    stbi_image_free(image_data);
    image.textureId = (ImTextureID)image_texture;
    return image;}
    
//==============| 𝗧𝗘𝗫𝗧𝗨𝗥𝗘 𝗗𝗘𝗙𝗜𝗡𝗘
TextureInfo Logo;
TextureInfo Bot_off;
TextureInfo Bot_on;
TextureInfo Enemy_off;
TextureInfo Enemy_on;

    
void InitTexture() {
Logo = CreateTexture(Logo_data, sizeof(Logo_data));
Bot_off = CreateTexture(Bot_off_data, sizeof(Bot_off_data));
Bot_on = CreateTexture(Bot_on_data, sizeof(Bot_on_data));
Enemy_off = CreateTexture(Enemy_off_data, sizeof(Enemy_off_data));
Enemy_on = CreateTexture(Enemy_on_data, sizeof(Enemy_on_data));
}

ImColor 紫色2 = ImColor(255,0,255);
ImColor 浅蓝 = ImColor(ImVec4(36/255.f, 249/255.f, 217/255.f, 255/255.f));
ImColor 蓝色 = ImColor(ImVec4(170/255.f, 203/255.f, 244/255.f, 0.95f));
ImColor 白色 = ImColor(ImVec4(255/255.f, 255/255.f, 258/255.f, 0.95f));
ImColor 浅粉 = ImColor(ImVec4(255/255.f, 200/255.f, 250/255.f, 0.95f));
ImColor 黑色 = ImColor(ImVec4(0/255.f, 0/255.f, 0/255.f, 0.7f));
ImColor 半黑 = ImColor(ImVec4(0/255.f, 0/255.f, 0/255.f, 0.18f));
ImColor 血色 = ImColor(ImVec4(0/255.f, 249/255.f, 0/255.f, 0.35f));
ImColor 红色 = ImColor(ImVec4(233/255.f, 55/255.f, 51/255.f, 0.95f));
ImColor 绿色 = ImColor(ImVec4(50/255.f, 222/215.f, 50/255.f, 0.95f));
ImColor 黄色 = ImColor(ImVec4(255/255.f, 255/255.f, 0/255.f, 0.95f));
ImColor 橘黄 = ImColor(ImVec4(255/255.f, 150/255.f, 30/255.f, 0.95f));
ImColor 粉红 = ImColor(ImVec4(220/255.f, 108/255.f, 1202/255.f, 0.95f));
ImColor 紫色 = ImColor(ImVec4(169/255.f, 120/255.f, 223/255.f, 0.95f));
ImColor 空白 = ImColor(ImVec4(1.0/255.f, 1.0/255.f, 1.0/255.f, 0.0f));
ImColor 青绿 = ImColor(ImVec4(145/255.f,232/255.f,135/255.f,255/255.f));
void HueText(const char* text, ImVec4 color){
static auto start_time = std::chrono::high_resolution_clock::now();
auto elapsed_seconds = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start_time).count() / 1000.0f; 
ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 0, 0,255)); //ImVec ji4(1.0f, 1.0f, 1.0f, 0.0f)); 
for (int i = 0; i < strlen(text); i++){
ImGui::SameLine();
float t = fmodf(elapsed_seconds + (float)i / (float)strlen(text), 1.0f); 
ImVec4 currentColor = ImVec4(color.x * t, color.y * t, color.z * t, color.w); 
ImGui::PushStyleColor(ImGuiCol_Text, currentColor); 
ImGui::Text("%c", text[i]); 
ImGui::PopStyleColor(); }
ImGui::PopStyleColor(); }
static float 旋转角度 = 0.0f;
const float 旋转速度 = 0.09999f;
auto 绘制彩虹FOV = [](float 半径, float 旋转 = 0.75f, int 段数 = 100) -> void {
// ImVec2 中心 = ImGui::GetIO().DisplaySize / 2; //abhi abhi
 ImVec2 中心 = ImVec2(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2);
for (int i = 0; i < 段数; ++i) {
float 起始角度 = (i / (float)段数) * 2.0f * IM_PI + 旋转;
float 结束角度 = ((i + 1) / (float)段数) * 2.0f * IM_PI + 旋转;
ImGui::GetBackgroundDrawList()->AddLine(
ImVec2(cos(起始角度) * 半径 + 中心.x, sin(起始角度) * 半径 + 中心.y),
ImVec2(cos(结束角度) * 半径 + 中心.x, sin(结束角度) * 半径 + 中心.y),
ImColor::HSV((float)i / (float)段数, 1.0f, 1.0f),
1.0f
);
}
};
	#define CREATE_COLOR(r, g, b, a) new float[4] {(float)r, (float)g, (float)b, (float)a};

namespace Active
{
inline int lastMotorcycleID = 0;
inline int newMotorcycleID = 0;
inline int lastScooterID = 0;
inline int newScooterID = 0;
inline int lastmonstertruckID = 0;
inline int newmonstertruckID = 0;
inline int lastBuggyID = 0;
inline int newBuggyID = 0;
inline int lastUazID = 0;
inline int newUazID = 0;
inline int lastDaciaID = 0;
inline int newDaciaID = 0;
inline int lastCoupeID = 0;
inline int newCoupeID = 0;
}

long Colorpoints(int index) {
    srand(index);

    int a = 255;
    int r = ((Color[rand() % sizeof(Color)] & 0xFF0000) >> 17);
    int g = ((Color[rand() % sizeof(Color)] & 0x00FF00) >> 9);
    int b = (Color[rand() % sizeof(Color)] & 0x0000FF);

    return IM_COL32(r, g, b, a);
}
long Colorpoints1(int index) {
    srand(index);

    int a = 130;
    int r = ((Color[rand() % sizeof(Color)] & 0xFF0000) >> 17);
    int g = ((Color[rand() % sizeof(Color)] & 0x00FF00) >> 9);
    int b = (Color[rand() % sizeof(Color)] & 0x0000FF);

    return IM_COL32(r, g, b, a);
}

void *run_thread(void *arguments)
{
switch ((int)arguments)
{
int dValue;
float fValue;
//======================================================//
case 4451:
if (RLFLY){
long c1 =
          getPointer(getPointer(getPointer(UE4 + 0x4F08EB8) + 0xA8) + 0x24C) +
          0x24; //
      long c2 =
          getPointer(getPointer(getPointer(getPointer(UE4 + 0x5090DC8) + 0x20) +
                                0x18) +
                     0x1C8) +
          0x3C8; //
      long c3 =
          getPointer(getPointer(getPointer(getPointer(UE4 + 0x5090DC8) + 0x20) +
                                0x2CC) +
                     0x310) +
          0x138; //
      long c4 =
          getPointer(getPointer(getPointer(getPointer(UE4 + 0x5090DC8) + 0x20) +
                                0x2CC) +
                     0x310) +
          0x1AC; //
      long c5 =
          getPointer(getPointer(getPointer(UE4 + 0x5090DC8) + 0x20) + 0x2CC) +
          0x60;
      long c6 =
          getPointer(getPointer(getPointer(UE4 + 0x5090DC8) + 0x20) + 0x2CC) +
          0x14F0; //
      long c7 =
          getPointer(getPointer(getPointer(UE4 + 0x5090DC8) + 0x20) + 0x2CC) +
          0x14F4; //
      long a1 =
          getPointer(getPointer(getPointer(UE4 + 0X5090DC8) + 0x20) + 0x2CC) +
          0x1558;
      writefloat(a1, 75);
      writefloat(c1, 1000000);
      writefloat(c2, 1.2);
      writefloat(c3, 70);
      writefloat(c4, 99999);
      writefloat(c5, 1.40);
      writefloat(c6, 9999);
      writefloat(c7, 9999);
      Write_Float(UE4 + 0xCBCB00, -3.83692277e21);
      Write_Float(UE4 + 0x2D107D0, 0.0f);
      Write_Float(UE4 + 0x2684E28, 999);
      Write_Float(UE4 + 0x2710C8C, 0.0f);
      Write_Float(UE4 + 0x26F9C00, 0.0f);
      Write_Float(UE4 + 0x2CB1EBC, 0.0f);
      Write_Float(UE4 + 0x2CB1EF4, 0.0f);
      Write_Float(UE4 + 0x2C3B974, 0.0f);
      Write_Float(UE4 + 0X2C3B98C, 0.0f);
      Write_Float(UE4 + 0x2704F44, 0.24);
      Patches.SLOX.Modify();
    } else {
      Patches.SLOX.Restore();
      Write_Float(UE4 + 0x2D107D0, -6.15262313e27);
      Write_Float(UE4 + 0x2CB1EBC, -5.5723836e27);
      Write_Float(UE4 + 0X2CB1EF4, -3.74440972e28);
      Write_Float(UE4 + 0xCBCB00, -3.83692277e21);
      Write_Float(UE4 + 0x2684E28, 0.0f);
      Write_Float(UE4 + 0x2704F44, 9.99999997e-7);
      Write_Float(UE4 + 0x2710C8C, -1.86389771e-20);
      Write_Float(UE4 + 0x2C3B974, 6.16304121e-33);
      Write_Float(UE4 + 0x2C3B98C, 2.64700415e-23);
      Write_Float(UE4 + 0x26F9C00, -3.74440972e28);
      long c1 =
          getPointer(getPointer(getPointer(getPointer(UE4 + 0x5090DC8) + 0x20) +
                                0x18) +
                     0x1C8) +
          0x3C8;
      long c2 =
          getPointer(getPointer(getPointer(getPointer(UE4 + 0x5090DC8) + 0x20) +
                                0x2CC) +
                     0x310) +
          0x138;
      long c3 =
          getPointer(getPointer(getPointer(getPointer(UE4 + 0x5090DC8) + 0x20) +
                                0x2CC) +
                     0x310) +
          0x1AC;
      long c4 =
          getPointer(getPointer(getPointer(UE4 + 0x5090DC8) + 0x20) + 0x2CC) +
          0x60;
      long c5 = getPointer(getPointer(UE4 + 0x50B7600) + 0xA8) + 0x30;
      long c6 =
          getPointer(getPointer(getPointer(UE4 + 0X5090DC8) + 0x20) + 0x2CC) +
          0x1558;
      writefloat(c1, 1);
      writefloat(c2, 35);
      writefloat(c3, 8192);
      writefloat(c4, 1);
      writefloat(c5, -980);
      writefloat(c6, 88);
    }
    break;


case 4449:
if(RLFLASHV2){
long b1 = readValueL(UE4 + 0x50A5EAC) + 0x20;
long b2 = readValueL(UE4 + 0x50A5EAC) +0x24;
long b3 = readValueL (readValueL(readValueL(UE4 + 0x5090DC8) +0x20)+0x2CC)+0x1558;
long b4 = readValueL(readValueL(readValueL(UE4 + 0x4F08EB8)+ 0xA8)+ 0x24C)+ 0x24;
long b5 = readValueL(readValueL(readValueL(UE4 + 0x5090DC8)+ 0x20)+0x2CC)+0x1558;
long b6 = readValueL(readValueL (readValueL(readValueL(UE4 + 0x5090DC8) +0x20)+0x18)+0x1C8)+0x3C8;
long b7 = readValueL(readValueL(readValueL(readValueL(UE4 + 0x5090DC8) + 0x20)+0x18)+0x1C8)+0x3D4;
long b8 = readValueL(readValueL(readValueL(readValueL(UE4 + 0x5090DC8) + 0x20) + 0x2CC)+0x310)+0x138;						
Write_Float(b1, 50);
Write_Float(b2, 50);
Write_Float(b3, 70);
Write_Float(b4, 100);
Write_Float(b5, 75);
Write_Float(b6, 0.1);
Write_Float(b7, 0.4);
Write_Float(b8, 70);
Patches.lulliflash1.Modify();
Patches.lulliflash2.Modify();
Patches.lulliflash3.Modify();
Patches.lulliflash4.Modify();
Patches.lulliflash5.Modify();
Patches.lulliflash6.Modify();
Patches.lulliflash7.Modify();
Patches.lulliflash8.Modify();
Patches.lulliflash9.Modify();
Patches.lulliflash10.Modify();
} else {
Patches.lulliflash1.Restore();
Patches.lulliflash2.Restore();
Patches.lulliflash3.Restore();
Patches.lulliflash4.Restore();
Patches.lulliflash5.Restore();
Patches.lulliflash6.Restore();
Patches.lulliflash7.Restore();
Patches.lulliflash8.Restore();
Patches.lulliflash9.Restore();
Patches.lulliflash10.Restore();
long b1 = readValueL(UE4 + 0x50A5EAC) + 0x20;
long b2 = readValueL(UE4 + 0x50A5EAC) +0x24;
long b3 = readValueL (readValueL(readValueL(UE4 + 0x5090DC8) +0x20)+0x2CC)+0x1558;
long b4 = readValueL(readValueL (readValueL(UE4 + 0x5090DC8) + 0x20)+0x2CC)+0x14F0;
long b5 = readValueL(readValueL (readValueL(UE4 + 0x5090DC8) + 0x20)+0x2CC)+0x14F4;
long b6 = readValueL(readValueL(readValueL(UE4 + 0x4F08EB8)+ 0xA8)+ 0x24C)+ 0x24;
long b7 = readValueL(readValueL (readValueL(readValueL(UE4 + 0x5090DC8) +0x20)+0x18)+0x1C8)+0x3C8;
long b8 = readValueL(readValueL(readValueL(readValueL(UE4 + 0x5090DC8) + 0x20)+0x18)+0x1C8)+0x3D4;
long b9 = readValueL(UE4 + 0x50A5EAC) + 0x20;
long b10 = readValueL(UE4 + 0x50A5EAC) +0x24;
long b11 = readValueL (readValueL(readValueL(UE4 + 0x5090DC8) +0x20)+0x2CC)+0x1558;
long b12 = readValueL(readValueL (readValueL(UE4 + 0x5090DC8) + 0x20)+0x2CC)+0x14F0;
long b13 = readValueL(readValueL(readValueL(readValueL(UE4 + 0x5090DC8) + 0x20) + 0x2CC)+0x310)+0x138;
long b14 = readValueL(readValueL(readValueL(UE4 + 0x4F08EB8)+ 0xA8)+ 0x24C)+ 0x24;
long b15 = readValueL(readValueL(readValueL(UE4 + 0x5090DC8)+ 0x20)+0x2CC)+0x1558;
long b16 = readValueL(readValueL (readValueL(readValueL(UE4 + 0x5090DC8) +0x20)+0x18)+0x1C8)+0x3C8;
long b17 = readValueL(readValueL(readValueL(readValueL(UE4 + 0x5090DC8) + 0x20)+0x18)+0x1C8)+0x3D4;						
Write_Float(b1, 120);
Write_Float(b2, 120);
Write_Float(b3, 88);
Write_Float(b4, 1);
Write_Float(b5, 479.5);
Write_Float(b6, 10000);
Write_Float(b7, 1);
Write_Float(b8, 0.002);
Write_Float(b9, 120);
Write_Float(b10, 120);
Write_Float(b11, 70);
Write_Float(b12, 888);
Write_Float(b13, 70);
Write_Float(b14, 100);
Write_Float(b15, 75);
Write_Float(b16, 0.1);
Write_Float(b17, 0.2);
}
break;

case 6://HEADSHOT ON
if (ACTIVE_ESP){
long f1 = getPointer(UE4 + 0x50A5EAC) +0x20;
long f2 = getPointer(UE4 + 0x50A5EAC) +0x24;
writefloat(f1, 999999);
writefloat(f2, 999999);
long mld1 = getPointer(getPointer(getPointer(getPointer(UE4 + 0x5090DC8)+0x20)+0x2CC)+0xB60)+0xD8;//
long mld2 = getPointer(getPointer(getPointer(getPointer(UE4 + 0x5090DC8)+0x20)+0x2CC)+0xB60)+0xDC;//
long mld3 = getPointer(getPointer(getPointer(getPointer(UE4 + 0x5090DC8)+0x20)+0x2CC)+0xB60)+0xE0;//
long mld4 = getPointer(getPointer(getPointer(getPointer(UE4 + 0x5090DC8)+0x20)+0x2CC)+0xB60)+0xE4;//
writefloat(mld1, 2009000);
writefloat(mld2, 2090000);
writefloat(mld3, 2090000);
writefloat(mld4, 2090000);  
kFox::SetSearchRange(RegionType::ANONYMOUS);
kFox::MemorySearch("25.0", Type::TYPE_FLOAT);
kFox::MemoryOffset("30.5", 4, Type::TYPE_FLOAT);
kFox::MemoryWrite("900", 0, Type::TYPE_FLOAT);
kFox::MemoryWrite("900", 4, Type::TYPE_FLOAT);
kFox::ClearResult();
kFox::SetSearchRange(RegionType::ANONYMOUS);
kFox::MemorySearch( "10.0", Type::TYPE_FLOAT);
kFox::MemoryOffset( "46.0", 4, Type::TYPE_FLOAT);
kFox::MemoryWrite( "99999", 0, Type::TYPE_FLOAT);
kFox::ClearResult();
MemoryPatch::createWithHex("libUE4.so", 0x11726B8, "00 00 00 00").Modify();
MemoryPatch::createWithHex("libUE4.so", 0x1172658, "00 00 00 00").Modify();
MemoryPatch::createWithHex("libUE4.so", 0x11726D8, "00 00 00 00").Modify();

MemoryPatch::createWithHex("libUE4.so", 0x21857B4,"00 00 00 00").Modify(); //small
MemoryPatch::createWithHex("libUE4.so", 0xDB51F8, "00 00 02 43").Modify(); //
	Write_Float(UE4 + 0x2A51040, 8.0f); //High damage
long a1 = getPointer(UE4 + 0X50A5EAC)+0x20;//改帧率
       long a2 = getPointer(UE4 + 0X50A5EAC)+0x24;//改帧率
       writefloat(a1,10000000);
       writefloat(a2,10000000);  
Patches.noshake1.Modify();
Patches.noshake2.Modify();
Patches.noshake3.Modify();
Patches.noshake4.Modify();
Patches.noshake5.Modify();
Patches.noshake6.Modify();
} else {
Patches.noshake1.Restore();
Patches.noshake2.Restore();
Patches.noshake3.Restore();
Patches.noshake4.Restore();
Patches.noshake5.Restore();
Patches.noshake6.Restore();
}
break;

case 101:
if (Godviewup) {
auto lund = (g_LocalPlayer + 0x140);
auto lundd = *(uintptr_t*)lund + 0x158;
float up;
Tools::PVM_ReadAddr((void *)(lundd), & up, sizeof(up));
while (true) {
Write<float>(lundd, up + 295);
if (!Godviewup) {
break;
}}}
case 102:
if (Godviewdown) {
auto lund = (g_LocalPlayer + 0x140);
auto lundd = *(uintptr_t*)lund + 0x158;
float up;
Tools::PVM_ReadAddr((void *)(lundd), & up, sizeof(up));
while (true) {
Write<float>(lundd, up - 295);
if (!Godviewdown) {
break;
}}}

    }

    return 0;
}



                            if (Config.Unlock) {
							auto objs = UObject::GetGlobalObjects();
for (int i = 0; i < objs.Num(); i++){
auto Object = objs.GetByIndex(i);
if (isObjectInvalid(Object))
continue;
if(Object->IsA(USTExtraGameInstance::StaticClass())) {
auto playerChar = (USTExtraGameInstance *) Object;          
playerChar->UserDetailSetting.PUBGDeviceFPSDef = 120;               
playerChar->UserDetailSetting.PUBGDeviceFPSLow = 120;        
playerChar->UserDetailSetting.PUBGDeviceFPSMid = 120;         
playerChar->UserDetailSetting.PUBGDeviceFPSHigh = 120; 
playerChar->UserDetailSetting.PUBGDeviceFPSHDR = 120;               
playerChar->UserDetailSetting.PUBGDeviceFPSUltralHigh = 120;
  }
}

}

//=========≠================≠==============ZevaEsp================≠==============≠================≠=======
void ZevaEsp(ImDrawList * draw) {
MemoryPatch::createWithHex(OBFUSCATE("libUE4"), 0x1639298,OBFUSCATE("00 F0 20 E3")).Modify();// termination
MemoryPatch::createWithHex("libanogs.so", 0xACAD2,"00 20 70 47").Modify();
MemoryPatch::createWithHex("libanogs.so", 0x8e88c,"00 20 70 47").Modify();
MemoryPatch::createWithHex("libanogs.so", 0x30D094,"00 00 00 00").Modify();
MemoryPatch::createWithHex("libanogs.so", 0x30D0D4,"00 00 00 00").Modify();
MemoryPatch::createWithHex("libanogs.so", 0x31A9f6,"00 00 00 00").Modify();
MemoryPatch::createWithHex("libanogs.so", 0x32F4a9,"00 00 00 00").Modify();
MemoryPatch::createWithHex("libanogs.so", 0x33a5f3,"00 00 00 00").Modify();
MemoryPatch::createWithHex("libanogs.so", 0x30D21C,"00 00 00 00").Modify();  // 10 year blocker
MemoryPatch::createWithHex("libanogs.so", 0x30D220,"00 00 00 00").Modify();  // 10 year blocker
MemoryPatch::createWithHex("libanogs.so", 0x49904,"00 20 70 47").Modify();  // 10 year blocker
MemoryPatch::createWithHex("libUE4.so", 0x16D7C40,"00 00 00 00").Modify();  // termination fix
MemoryPatch::createWithHex("libanogs.so", 0x8e5f6,"00 20 70 47").Modify();  // 1 day fix 
MemoryPatch::createWithHex("libanogs.so", 0x8E6E4,"00 20 70 47").Modify();  //  1 day fix  
MemoryPatch::createWithHex("libanogs.so", 0X49754, "00 20 70 47",4).Modify(); // paid crash fixer

if(SKYSHOT){
MemoryPatch::createWithHex("libUE4.so", 0x2648B80, "00 00 00 00");
MemoryPatch::createWithHex("libUE4.so", 0x26C4CAC, "00 00 00 00");
MemoryPatch::createWithHex("libUE4.so", 0x2742334, "00 00 00 00");
MemoryPatch::createWithHex("libUE4.so", 0x2742354, "00 00 00 00");
MemoryPatch::createWithHex("libUE4.so", 0x1269148, "00 00 00 00");
MemoryPatch::createWithHex("libUE4.so", 0x126914C, "00 00 00 00");
auto Head = *(uintptr_t *) (g_LocalPlayer + 0x117c);
    if (Head) {
    auto Head2 = *(uintptr_t *) (Head + 0x454);
    if (Head2){
    auto Head3 = *(uintptr_t *) (Head2 + 0x8e0);
  *(float *) (Head3 + 0x03F0) = 99999.0f;
  *(float *) (Head3 + 0x04A0) = 99999.0f;
  *(float *) (Head3 + 0x04EC) = 9999.0f;
  *(float *) (Head3 + 0x03C4) = 5.0f;}}
MemoryPatch::createWithHex("libUE4.so", 0x26F9C00, "00 00 00 00",4).Modify();
} else {
MemoryPatch::createWithHex("libUE4.so", 0x26F9C00, "10 FA F1 EE",4).Modify();
}

 if(Config.SilentAim.SKYUP){
long a1 = getPointer(getPointer(UE4 + 0x50B7600) + 0xA8)+0x30;
writefloat(a1,5000);
}
if(Config.SilentAim.STABLE){
long a1 = getPointer(getPointer(UE4 + 0x50B7600) + 0xA8)+0x30;
writefloat(a1,0);
}
if(Config.SilentAim.DOWE){
long a1 = getPointer(getPointer(UE4 + 0x50B7600) + 0xA8)+0x30;
writefloat(a1,-2500);
}

if(Config.SilentAim.DOWES){
long a1 = getPointer(getPointer(UE4 + 0x50B7600) + 0xA8)+0x30;
writefloat(a1,-300);
}


for (auto &i: items_data) {
int itemCount = 0;
for (auto &item: i[("Items")]) {
item[("itemName")].get<std::string>().c_str();
Items[item[("itemId")].get<int>()] = true;
itemCount++;
if (itemCount % 4 != 0 && &item != &i[("Items")].back()) {
}
}
}

if(bot) {
MemoryPatch::createWithHex("libanogs.so", 0x4BB24,  "01 20 70 47", 4).Modify();
MemoryPatch::createWithHex("libanogs.so", 0xACAD2,  "00 20 70 47", 4).Modify();
MemoryPatch::createWithHex("libanogs.so", 0x30D2EC, "00 00 00 00", 4).Modify();
}

if (RLFLY) {
    ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(0, 0, 0, 255));
    ImGui::PushStyleColor(ImGuiCol_MenuBarBg, IM_COL32(0, 0, 0, 255));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(0, 0, 0, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.3f);

    ImGui::SetNextWindowPos(ImVec2(635, 170), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("SLOX", &Config.PlayerESP.AdvAlert,
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoScrollbar))
    {
        // 🔺 Common Red Style
        ImVec4 normal = ImColor(220, 24, 17, 255);
        ImVec4 hover = ImColor(255, 40, 30, 255);
        ImVec4 active = ImColor(0, 255, 0, 255);

        auto ApplyButtonColor = [&](bool condition = false) {
            if (condition)
                ImGui::PushStyleColor(ImGuiCol_Button, active);
            else
                ImGui::PushStyleColor(ImGuiCol_Button, normal);

            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hover);
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, active);
        };

        auto ResetButtonColor = [&]() {
            ImGui::PopStyleColor(3);
        };

        // 🔼 UP BUTTON
        ApplyButtonColor();
        if (ImGui::Button(ICON_FA_ARROW_UP"", ImVec2(56, 49))) {
            long a1 = getPointer(getPointer(UE4 + 0x50B7600) + 0xA8) + 0x30;
            writefloat(a1, 5000);
        }
        ResetButtonColor();

        ImGui::SameLine();

        // ▶ PLAY BUTTON
        ApplyButtonColor();
        if (ImGui::Button(ICON_FA_PLAY"", ImVec2(56, 49))) {
            long a1 = getPointer(getPointer(UE4 + 0x50B7600) + 0xA8) + 0x30;
            writefloat(a1, 0);
        }
        ResetButtonColor();

        ImGui::SameLine();

        // 🔽 DOWN BUTTON
        ApplyButtonColor();
        if (ImGui::Button(ICON_FA_ARROW_DOWN"", ImVec2(56, 49))) {
            long b1 = getPointer(getPointer(UE4 + 0x50B7600) + 0xA8) + 0x30;
            writefloat(b1, -3000);
        }
        ResetButtonColor();

        ImGui::SameLine();

        // ⏬ SOFT DOWN BUTTON
        ApplyButtonColor();
        if (ImGui::Button(ICON_FA_ARROW_CIRCLE_DOWN"", ImVec2(56, 49))) {
            long b1 = getPointer(getPointer(UE4 + 0x50B7600) + 0xA8) + 0x30;
            writefloat(b1, -300);
        }
        ResetButtonColor();

        ImGui::SameLine();

        // 🚫 TOGGLE BUTTON
        bool isActive = RLFLY;
        ApplyButtonColor(isActive);
        if (ImGui::Button(ICON_FA_BAN"", ImVec2(56, 49))) {
            pthread_t t;
            pthread_create(&t, 0, run_thread, (void *)(4451));
            RLFLY = !RLFLY;
        }
        ResetButtonColor();

        ImGui::PopStyleColor(5);
        ImGui::PopStyleVar(1);
    }
}

 //=====================================================================//
if(ACTIVE_ESP){
MemoryPatch::createWithHex(OBFUSCATE("libgcloud.so"), 0x62FFC,OBFUSCATE("1E FF 2F E1")).Modify();
} else {
MemoryPatch::createWithHex("libgcloud.so", 0x62FFC,"89 EA 04 04").Modify();// Iceland
}
//=====================================================================//
static float fps = 0.0f;
fps = ImGui::GetIO().Framerate;
char FTxOP[32];
snprintf(FTxOP, sizeof(FTxOP), OBFUSCATE("%.2f"), fps);
draw->AddText(NULL,35.0f,{((float) density / 10.0f), 35}, IM_COL32(255, 0, 0, 255),FTxOP);




//=====================================================================//

if(ACTIVE_ESP){
Config.PlayerESP.Line = true;
Config.PlayerESP.Distance = true;
Config.PlayerESP.Health = true;
Config.PlayerESP.Skeleton = true;
Config.PlayerESP.Name = true;
Config.SilentAim.Enable = true;
Config.PlayerESP.TeamID = true;
Config.AimBot.VisCheck = true;
Config.PlayerESP.GameInfo = true;
Config.PlayerESP.Alert360 = true;
AutoFire2 = true;
SLOXCROSS = true;
Write_Float(UE4 + 0x1949A58, 0.0f); // No grass
}else{
AutoFire2 = false;
SLOXCROSS = false;
Config.PlayerESP.Line = false;
Config.PlayerESP.Distance = false;
Config.PlayerESP.Health = false;
Config.PlayerESP.TeamID = false;
Config.PlayerESP.Skeleton = false;
Config.PlayerESP.Name = false;
Config.SilentAim.Enable = false;
Config.AimBot.VisCheck = false;
Config.PlayerESP.GameInfo = false;
Config.PlayerESP.Alert360 = false;
}


//=====================================================================//
int totalEnemies = 0, totalBots = 0;
uintptr_t localPlayer = 0, localController = 0/*, localWeapon = 0*/;


SDK::ASTExtraPlayerCharacter *ZevaPlayer = 0;
SDK::ASTExtraPlayerController *ZevaController = 0;
SDK::ASTExtraShootWeapon *localWeapon = 0;

auto ALFAS = Zeva_Actors();
    
    for (int i = 0; i < ALFAS.size(); i++){
        auto ALFAS_xD = ALFAS[i];
        if (isObjectInvalids(ALFAS_xD))
            continue;
        if (ALFAS_xD->IsA(SDK::ASTExtraPlayerController::StaticClass())){
            ZevaController = (SDK::ASTExtraPlayerController *)ALFAS_xD;
            break;
        }
    }
    
	

	
    if (ZevaController){
    for (int i = 0; i < ALFAS.size(); i++){
        auto ALFAS_xD = ALFAS[i];
        if (isObjectInvalids(ALFAS_xD))
            continue;
        if (ALFAS_xD->IsA(SDK::ASTExtraPlayerCharacter::StaticClass())){
            if (((SDK::ASTExtraPlayerCharacter *)ALFAS_xD)->PlayerKey == ZevaController->PlayerKey){
                ZevaPlayer = (SDK::ASTExtraPlayerCharacter *)ALFAS_xD;
                break;
            }
        }
    }
}

 
for (int i = 0; i < ALFAS.size(); i++) {
          auto ALFAS_xD = ALFAS[i];
       if (isObjectInvalids(ALFAS_xD))
          continue;

		  }

uintptr_t GameWorld = getGWorld();
if (GameWorld) {
uintptr_t NetDriver = * (uintptr_t *)(GameWorld + World_NetDriver);
if (NetDriver) {
uintptr_t ServerConnection = * (uintptr_t *)(NetDriver + NetDriver_ServerConnection);
if (ServerConnection) {
localController = * (uintptr_t *)(ServerConnection + Player_PlayerController);
}}}
    
if (localController) {
auto Actors = getActors();
for (auto Actor : Actors) {
if (!isObjectPlayer(Actor))
continue;
if ( * (uint32_t *)(Actor + UAECharacter_PlayerKey) == * (uint32_t *)(localController + UAEPlayerController_PlayerKey)) {
localPlayer = Actor;
break;
}}
if (localPlayer) {
if (Config.SilentAim.Enable)
        {
            auto WeaponManagerComponent = AlFAS_LocalPlayer->WeaponManagerComponent;
            if (WeaponManagerComponent)
            {
                auto propSlot = WeaponManagerComponent->GetCurrentUsingPropSlot();
                if ((int)propSlot.GetValue() >= 1 && (int)propSlot.GetValue() <= 3)
                {
                    auto CurrentWeaponReplicated =
                    (ASTExtraShootWeapon *)
                    WeaponManagerComponent->CurrentWeaponReplicated;
                    if (CurrentWeaponReplicated)
                    {
                        auto ShootWeaponComponent =
                        CurrentWeaponReplicated->ShootWeaponComponent;
                        if (ShootWeaponComponent)
                        {
                            int shoot_event_idx = 140;
                            auto VTable = (void **)ShootWeaponComponent->VTable;
                            auto f_mprotect = [](uintptr_t addr, size_t len,
                            int32_t prot) -> int32_t
                            {
                                static_assert(PAGE_SIZE == 4096);
                                constexpr size_t page_size = static_cast<size_t>(PAGE_SIZE);
                                void *start = reinterpret_cast<void *>(addr & -page_size);
                                uintptr_t end = (addr + len + page_size - 20) & -page_size;
                                return mprotect(start, end - reinterpret_cast<uintptr_t>(start), prot);
                            };
                            if (VTable && (VTable[shoot_event_idx] != shoot_event))
                            {
                                orig_shoot_event =
                                decltype(orig_shoot_event)(VTable[shoot_event_idx]);
                                f_mprotect((uintptr_t)(&VTable[shoot_event_idx]),
                                sizeof(uintptr_t), PROT_READ | PROT_WRITE);
                                VTable[shoot_event_idx] = (void *)shoot_event;
                            }
                        }
                    }
                }
            }
        }
Vector3 myPos = GetBonePos(localPlayer, 0);
            int myTeamID = *(int *)(localPlayer + UAECharacter_TeamID);
            ImU32 U1SCOLOR, U1HPCOLOR;
            ImU32 SCOLOR, SCOLOR2, SCOLOR3, SCOLOR4, NAME,HPColor;
            for (auto Actor : Actors) {
                if (isObjectPlayer(Actor)) {
                    if (Actor == localPlayer)
                        continue;
                    int TeamID = * (int *)(Actor + UAECharacter_TeamID);
                    if (TeamID == myTeamID)
                        continue;
                    bool bDead = * (bool *)(Actor + STExtraCharacter_bDead);
                    if (bDead)
                        continue;
                    bool isBot = * (bool *)(Actor + UAECharacter_bIsAI);
                    float Distance = GetDistanceTo(Actor) / 100.f;
                    if (Distance > 400.f)
                        continue;
                    if (Config.PlayerESP.NoBot)
                        if (isBot)
                            continue;
                    
//=====================================================================//

                    SCOLOR = IM_COL32(255, 255, 255, 255);
                    SCOLOR3 = IM_COL32(255, 255, 255, 255);
                    SCOLOR2 = IM_COL32(255, 140, 26, 255);
                    SCOLOR4 = IM_COL32(255, 140, 26, 255); 
              //      HPCOLOR = IM_COL32(0, 255, 0, 200);
              
                    if (IsLineOfSightTo(Actor)) {
                    SCOLOR = IM_COL32(26, 255, 255, 255);
                    SCOLOR3 = IM_COL32(26, 255, 255, 255);
                    SCOLOR2 = IM_COL32(255, 0, 0, 255);
                    SCOLOR4 = IM_COL32(255, 0, 0, 255);
                    
                    }
                    
//=====================================================================//
if (isBot) {
   totalBots++;
   U1SCOLOR = IM_COL32(000, 255, 000, 255);  // BOT NOT OPEN
   U1HPCOLOR = IM_COL32(000, 255, 000, 170);  // BOT NOT OPEN
   NAME = IM_COL32(255, 255, 255, 255);
   
if (IsLineOfSightTo(Actor)) {
   U1SCOLOR = IM_COL32(255, 000, 000, 255);  // BOT OPEN
   U1HPCOLOR = IM_COL32(255, 000, 000, 170);  // BOT OPEN
   NAME = IM_COL32(255, 255, 255, 255);
       }
    } else {
   totalEnemies++;
   U1SCOLOR = IM_COL32(000, 255, 000, 255);  // PLAYER NOT OPEN 
   U1HPCOLOR = IM_COL32(000, 255, 000, 170);  // PLAYER NOT OPEN  
   NAME = IM_COL32(255, 255, 255, 255);
   
if (IsLineOfSightTo(Actor)) {
   U1SCOLOR = IM_COL32(255, 000, 000, 255);  // PLAYER OPEN 
   U1HPCOLOR = IM_COL32(255, 000, 000, 170);  // PLAYER OPEN 
   NAME = IM_COL32(255, 255, 255, 255);
          }
		}
                    
//=====================================================================//

Vector3 RootPos = GetBonePos(Actor, 0);
Vector3 RootPosSC = WorldToScreen(RootPos);
Vector3 HeadPosSC = WorldToScreen(GetBonePos(Actor, 6));
                    
//=====================================================================//


if (selectedESP == 0) {

if (Config.PlayerESP.Alert360) {
bool shit = false;
Vector3 MyPosition, EnemyPosition;
auto CurrentVehiclea = *(uintptr_t *) (Actor + STExtraCharacter_CurrentVehicle);
if (CurrentVehiclea) {
auto RootComponent = *(uintptr_t *)(CurrentVehiclea + Actor_RootComponent);
if (RootComponent) {
MyPosition = *(Vector3 *)(RootComponent + SceneComponent_RelativeLocation);}
} else {
auto RootComponent = *(uintptr_t *)(Actor + Actor_RootComponent);
if (RootComponent) {
MyPosition = *(Vector3 *)(RootComponent + SceneComponent_RelativeLocation);}}
auto CurrentVehicle = *(uintptr_t *) (localPlayer + STExtraCharacter_CurrentVehicle);
if (CurrentVehicle) {
auto RootComponent = *(uintptr_t *)(CurrentVehicle + Actor_RootComponent);
if (RootComponent) {
EnemyPosition = *(Vector3 *)(RootComponent + SceneComponent_RelativeLocation);}
} else {
auto RootComponent = *(uintptr_t *)(localPlayer + Actor_RootComponent);
if (RootComponent) {
EnemyPosition = *(Vector3 *)(RootComponent + SceneComponent_RelativeLocation);}}
Vector3 EntityPos = WorldToRadar(GetPOV().Rotation.Yaw, MyPosition, EnemyPosition, NULL, NULL, Vector3(glWidth, glHeight, 0), shit);
Vector3 angle = Vector3();
Vector3 forward = Vector3((float)(glWidth / 2) - EntityPos.X, (float)(glHeight / 2) - EntityPos.Y, 0.0f);
VectorAnglesRadar(forward, angle);
const auto angle_yaw_rad = DEG2RAD(angle.Y + 180.f);
const auto new_point_x = (glWidth / 2) + (55) / 2 * 8 * cosf(angle_yaw_rad);  
const auto new_point_y = (glHeight / 2) + (55) / 2 * 8 * sinf(angle_yaw_rad);  
std::array<Vector3, 3> points { Vector3(new_point_x - ((90) / 4 + 3.5f) / 2, new_point_y - ((55) / 4 + 3.5f) / 2, 0.f), Vector3(new_point_x + ((90) / 4 + 3.5f) / 4, new_point_y, 0.f), Vector3(new_point_x - ((90) / 4 + 3.5f) / 2, new_point_y + ((55) / 4 + 3.5f) / 2, 0.f)};
std::string s;
s += std::to_string((int)Distance);
RotateTriangle(points, angle.Y + 180.f);  
draw->AddCircle(ImVec2(new_point_x, new_point_y), 13.0f, IM_COL32(255, 255, 255, 255));
draw->AddCircleFilled(ImVec2(new_point_x, new_point_y), 8.0f, U1SCOLOR);}

// =============== - - - - - =============== //

if (RootPosSC.Z > 0 && HeadPosSC.Z > 0) {

// =============== - - - - - =============== //

if (Config.PlayerESP.Line) {
draw->AddLine({(float)glWidth / 2, 90}, {HeadPosSC.X, HeadPosSC.Y - 45.0f}, U1SCOLOR, 1.5f);
} else if (Config.PlayerESP.Line) {
draw->AddLine({(float)glWidth / 2, 90}, {HeadPosSC.X, HeadPosSC.Y}, U1SCOLOR, 1.5f);}

// =============== - - - - - =============== //

if (Config.PlayerESP.Skeleton) {
static std::vector < std::vector < int>> skeleton {
{BoneID::neck_01,BoneID::clavicle_r,BoneID::upperarm_r,
BoneID::lowerarm_r,BoneID::hand_r,BoneID::item_r},
{BoneID::neck_01,BoneID::clavicle_l,BoneID::upperarm_l,
BoneID::lowerarm_l,BoneID::hand_l,BoneID::item_l},
{BoneID::Head,BoneID::neck_01,BoneID::spine_03,
BoneID::spine_02,BoneID::spine_01,BoneID::pelvis},
{BoneID::pelvis,BoneID::thigh_r,BoneID::calf_r,
BoneID::foot_r},
{BoneID::pelvis,BoneID::thigh_l,BoneID::calf_l,
BoneID::foot_l}};
for (const auto & boneStructure: skeleton) {
int lastBone = 0;
for (int currentBone: boneStructure) {
if (lastBone != 0) {
Vector3 boneFrom = WorldToScreen(GetBonePos(Actor, currentBone));
Vector3 boneTo = WorldToScreen(GetBonePos(Actor, lastBone));
if (boneFrom.Z > 0 && boneTo.Z > 0) {
draw->AddLine({boneFrom.X, boneFrom.Y}, {boneTo.X, boneTo.Y}, U1SCOLOR, 1.8f);}}
lastBone = currentBone;}}}
ImVec2 rectCenter;

// =============== - - - - - =============== //

if (Config.PlayerESP.Health){
auto PlayerHealth = *(float *)(uintptr_t(Actor) + STExtraCharacter_Health);
auto PlayerHealthMax = *(float *)(uintptr_t(Actor) + STExtraCharacter_HealthMax);
int CurHP = std::clamp(static_cast < int > (PlayerHealth), 0, static_cast < int > (PlayerHealthMax));
int MaxHP = static_cast < int > (PlayerHealthMax);
long HPColor;
HPColor = U1HPCOLOR;
float boxWidth = density / 1.6f;
boxWidth -= std::min(
((boxWidth / 2) / 0.001f) * Distance,
boxWidth / 2);
float boxHeight = boxWidth * 0.15f;
ImVec2 vStart = {HeadPosSC.X - (boxWidth / 2), HeadPosSC.Y - (boxHeight * 2.001f)};
ImVec2 vEndFilled = {vStart.x + (CurHP * boxWidth / MaxHP), vStart.y + boxHeight};										
ImVec2 vEndRect = {vStart.x + boxWidth, vStart.y + boxHeight};																
draw->AddRectFilledMultiColor(vStart, vEndFilled, 
IM_COL32(0, 0, 0, 155), HPColor, HPColor, IM_COL32(0, 0, 0, 155));												
draw->AddRect(vStart, vEndRect,
U1SCOLOR, 0.0f);}

// =============== - - - - - =============== //

if (Config.PlayerESP.Name){
float boxWidth = density / 1.6f;
boxWidth -= std::min(((boxWidth / 2) / 00.0f) * Distance, boxWidth / 2);
float boxHeight = boxWidth * 0.15f;
std::string s;
if (isBot) {
s += "  BOT";
} else {
s += (*(MString *)(Actor + UAECharacter_PlayerName)).ToString();}
draw->AddText(NULL, ((float) density / 25.0f),
{HeadPosSC.X - (boxWidth / 3.1f),
HeadPosSC.Y - (boxHeight * 1.83f)},
NAME,
s.c_str());}
	
// =============== - - - - - =============== //

if (Config.PlayerESP.Name) {
float boxWidth = density / 1.6f;
boxWidth -= std::min(((boxWidth / 2) / 00.0f) * Distance, boxWidth / 2);
float boxHeight = boxWidth * 0.15f;
std::string s;
s += std::to_string((int)TeamID);
draw->AddText(NULL, ((float) density / 25.0f), {HeadPosSC.X - (boxWidth / 2.3f), HeadPosSC.Y - (boxHeight * 1.83f)},
NAME, s.c_str());}

// =============== - - - - - =============== //

if (Config.PlayerESP.Distance) {
std::string s = std::to_string((int) Distance) + "M";
auto textSize = ImGui::CalcTextSize2(s.c_str(), 0, ((float) density / 25.0f));
ImVec2 textPos(RootPosSC.X - (textSize.x / 2.0f), RootPosSC.Y);
draw->AddText(NULL, ((float) density / 25.0f), textPos, IM_COL32(255, 252, 0, 255), s.c_str());}

// =============== - - - - - =============== //

if (Config.PlayerESP.Distance) {
std::string weaponname;
weaponname += "Fist";
		
float boxWidth = density / 1.8f;
boxWidth -= std::min(((boxWidth / 2) / 00.0f) * Distance, boxWidth / 2);
float boxHeight = boxWidth * 0.19f;
std::string miri;
auto shit =  * (uintptr_t *)(Actor + 0x117c);
if (shit) {
auto weaponname = (uint8_t ( *)(uintptr_t))(UE4 + 0x12dbd50); 
if (weaponname(shit) >= 1 && weaponname(shit) <= 3) {
auto getPatch = *(uintptr_t *) (shit + 0x454);
auto GetMIRI = (int( *)(uintptr_t))(UE4 + 0x12b64e4);
if (getPatch) {
auto code = GetMIRI(getPatch);
auto ammo = *(int*) (getPatch + 0x7f8);
auto bullet = *(int *) (getPatch + 0x7fc);
if (
code == 108004 || 
code == 108003 || 
code == 108002 || 
code == 108001 || 
code == 108000 || 
code == 108005 || 
code == 108006 || 
code == 108007)
continue;
miri += "";
switch (code) {

case 101001: miri += "AKM"; break;
case 101002: miri +=  "M16A4"; break;
case 101003: miri +=  "SCAR-L"; break;
case 101004: miri +=  "M416"; break;
case 101005: miri +=  "Groza";break;
case 101006: miri +=  "AUG"; break;
case 101007: miri +=  "QBZ"; break;
case 101008: miri +=  "M762"; break;
case 101009: miri +=  "Mk47"; break;
case 101010: miri +=  "G36C"; break;
case 101100: miri +=  "FAMAS"; break;
case 105001: miri +=  "M249"; break;
case 105002: miri +=  "DP-28"; break;
case 102001: miri +=  "UZI"; break;
case 102002: miri +=  "UMP45"; break;
case 102003: miri +=  "Vector"; break;
case 102004: miri +=  "Tommy"; break;
case 102005: miri +=  "Bizon"; break;
case 102007: miri +=  "Skorpion"; break;
case 103001: miri +=  "Kar98K"; break;
case 103002: miri +=  "M24"; break;
case 103003: miri +=  "AWM"; break;
case 103004: miri +=  "SKS"; break;
case 103005: miri +=  "VSS"; break;
case 103006: miri +=  "Mini14"; break;
case 103007: miri +=  "Mk14"; break;
case 103008: miri +=  "Win94"; break;
case 103009: miri +=  "SLR"; break;
case 103010: miri +=  "QBU"; break;
case 103011: miri +=  "Mosin"; break;
case 103100: miri +=  "Mk12"; break;
case 104001: miri +=  "S686"; break;
case 104002: miri +=  "S1897"; break;
case 104003: miri +=  "S12K"; break;
case 104004: miri +=  "M1014"; break;
case 106006: miri +=  "Sawed-off"; break;
case 106001: miri +=  "P1911"; break;
case 106003: miri +=  "R1895"; break;
case 106004: miri +=  "P18C"; break;
case 106005: miri +=  "R45"; break;
case 106008: miri +=  "Vz61"; break;
case 106010: miri +=  "Desert Eagle"; break;
case 107001: miri +=  "Crossbow"; break;
case 108001: miri +=  "vcMachete"; break;
case 108002: miri +=  "Crowbar"; break;
case 108003: miri +=  "Sickle"; break;
case 108004: miri +=  "Pan"; break;
case 201001: miri +=  "Choke "; break;
case 103012: miri += "AMR Sniper"; break;
default: break;
}
miri += " : ";
	 
miri += std::to_string((int)ammo);
}}

auto textSize = ImGui::CalcTextSize2(miri.c_str(), 0, ((float) density / 25.0f));
draw->AddText(NULL, ((float) density /25.0f), 
{RootPosSC.X - (textSize.x / 2.0f), RootPosSC.Y + 12.f}, 
IM_COL32(255, 255, 255, 255), miri.c_str());}}

}

// =============== - - - - - =============== //

}else if (selectedESP == 1) {

if (Config.PlayerESP.Alert360) {
Vector2 screen(glWidth, glHeight);
Vector2 location(RootPosSC.X, HeadPosSC.Y);
int borders = isOutsideSafezone(location, screen);
if (borders != 0) {
std::string s = std::to_string((int)Distance) + "M";
float mScale = glHeight / (float)1080;
auto hintTextRenderPos = pushToScreenBorder(location, screen, borders, -(int)((mScale * 63)));
ImVec2 circleCenter(hintTextRenderPos.X, hintTextRenderPos.Y);
draw->AddCircleFilled(circleCenter, mScale * 50, IM_COL32(255, 0, 0, 140), 06.f);
ImVec2 textSize = ImGui::CalcTextSize(s.c_str(), 0, ((float) density / 22.0f));
ImVec2 textPosition(circleCenter.x - textSize.x * 0.5f, circleCenter.y - textSize.y * 0.5f);
draw->AddText(NULL, ((float)density / 30.0f), textPosition, IM_COL32(255, 255, 255, 255), s.c_str());
}
}


if (RootPosSC.Z > 0 && HeadPosSC.Z > 0) {

// =============== - - - - - =============== //

if (Config.PlayerESP.Line) {
if (isBot) {
draw->AddLine({(float) glWidth / 2, 90}, {HeadPosSC.X, HeadPosSC.Y},
SCOLOR, 0.6f);
} else if (!isBot) {
draw->AddLine({(float) glWidth / 2, 90}, {HeadPosSC.X, HeadPosSC.Y},
SCOLOR, 0.6f);
}
if (IsLineOfSightTo(Actor)) {
draw->AddLine({(float) glWidth / 2, 90}, {HeadPosSC.X, HeadPosSC.Y},
SCOLOR, 0.6f);
}
}

// =============== - - - - - =============== //

if (Config.PlayerESP.Box) {
float boxHeight = abs(HeadPosSC.Y - RootPosSC.Y);
float boxWidth = boxHeight * 0.65f;
ImVec2 vStart = {HeadPosSC.X - (boxWidth / 2), HeadPosSC.Y};
ImVec2 vEnd = {vStart.x + boxWidth, vStart.y + boxHeight};
draw->AddRect(vStart, vEnd, SCOLOR, 1.5f, 240, 2.0f);
}

// =============== - - - - - =============== //
	 
if (RootPosSC.Z > 0 && HeadPosSC.Z > 0) {

if (Config.PlayerESP.Line) {
if (!Actor) return;
if (HeadPosSC.X == 0 && HeadPosSC.Y == 0) return;

float Health = *(float*)(Actor + STExtraCharacter_Health); 

auto LineOfSightTo = (bool (*)(uintptr_t, uintptr_t, Vector3, bool))(*(uintptr_t *)(*(uintptr_t *)(localController) + 0x35C));

bool isVisible = LineOfSightTo(localController, Actor, {0, 0, 0}, true);
bool IsAI = *(bool*)(Actor + UAECharacter_bIsAI);
uintptr_t PlayerNamePTR = *(uintptr_t*)(Actor + UAECharacter_PlayerName); 

// =============== - - - - - =============== //

long boxColor;
if (isVisible) {

if (IsAI) {

boxColor = IM_COL32(20, 255, 255, 255);
} else {

boxColor = IM_COL32(255, 255, 255, 255); }
} else {

if (IsAI) {

boxColor = IM_COL32(255, 0, 0, 255);
} else {
boxColor = IM_COL32(255, 0, 0, 255);}}

// =============== - - - - - =============== //

if (Config.PlayerESP.Name || Config.PlayerESP.Distance)
{
std::string nameText;
std::string distanceText;
if(Config.PlayerESP.Name){
if (isBot) {
nameText += "Bot";
} else {
nameText += (*(FString *) (Actor +
UAECharacter_PlayerName)).ToString();
}

if (Config.PlayerESP.Distance) {
distanceText += (!nameText.empty() ? ("") : "") +
std::to_string(static_cast<int>(Distance)) + ("m");
}
auto nameTextSize = ImGui::CalcTextSize2(nameText.c_str(), 0, 27.0f);
auto distanceTextSize = ImGui::CalcTextSize2(distanceText.c_str(), 0, 25.0f);

DrawTextWithBorder(draw, nameText, {RootPosSC.X - (nameTextSize.x / 2), RootPosSC.Y}, IM_COL32(255, 255, 0, 255), outlinecolor, 20.0f);
DrawTextWithBorder(draw, distanceText, {RootPosSC.X - (distanceTextSize.x / 2), RootPosSC.Y + 30}, IM_COL32(255, 255, 255, 255), outlinecolor, 20.0f);
}}
/*if (Config.ESPMenu.Name) {
float boxWidth = density / 1.8f;
boxWidth -= std::min(((boxWidth / 2) / 00.0f) * Distance, boxWidth / 2);
float boxHeight = boxWidth * 0.19f;
std::string s;
if (isBot) {
s += "Bot";
} else {
s += (*(FString *)(Actor + UAECharacter_PlayerName)).ToString();
}
auto textSize = ImGui::CalcTextSize2(s.c_str(), 0, ((float) density / 25.0f));
draw->AddText(NULL, ((float)density / 22.0f), {HeadPosSC.X - (textSize.x / 2), HeadPosSC.Y - (boxHeight * 1.40f)}, ImColor(255, 255, 255, 255), s.c_str());
}*/

                        if (Config.PlayerESP.Distance) {
                            std::string s = std::to_string((int) Distance) + "M";
							auto textSize = ImGui::CalcTextSize2(s.c_str(), 0, ((float) density / 22.0f));
							ImVec2 textPos(RootPosSC.X - (textSize.x / 2.0f), RootPosSC.Y);
							draw->AddText(nullptr, ((float) density / 18.0f), textPos, IM_COL32(219, 153, 9, 255), s.c_str());
						}

// =============== - - - - - =============== //

if (Config.PlayerESP.Health) {
float Health = * (float *)(Actor + STExtraCharacter_Health);
                            float HealthMax = * (float *)(Actor + STExtraCharacter_HealthMax);
                            int CurHP = (int) std::max(0, std::min((int) Health, (int) HealthMax));
                          
       
       std::string s;
        long HPColor;
        if (Health < 2)                         
                   HPColor = IM_COL32(255, 255, 255, 60);
         else if (Health < 25)                         
                   HPColor = IM_COL32(255, 0, 0, 240);
                     else if (Health < 50)
                  HPColor = IM_COL32(237, 175, 31, 255);
                     else if ( Health < 85)
                 HPColor = IM_COL32(0,255,0,255);
                  else
                  HPColor = IM_COL32(0,255,0,255);

                              float boxWidth = density / 5.0f;
boxWidth -= std::min(((boxWidth / 2) / 20.0f) * Distance, boxWidth / 3);
float boxHeight = boxWidth * 0.06f;
ImVec2 vStart = { HeadPosSC.X - (boxWidth / 2), HeadPosSC.Y - (boxHeight * 2.2f) };
ImVec2 vEndFilled = { vStart.x + (CurHP * boxWidth / HealthMax), vStart.y + boxHeight };
ImVec2 vEndRect = { vStart.x + boxWidth, vStart.y + boxHeight };
draw->AddRectFilled(vStart, vEndFilled, HPColor);
draw->AddRect(vStart, vEndRect, IM_COL32(0, 0, 0, 155));
auto textSize = ImGui::CalcTextSize2(s.c_str(), 0, ((float) density / 25.0f));
draw->AddText(NULL, ((float)density / 17.0f), {HeadPosSC.X - (textSize.x / 2), HeadPosSC.Y - (boxHeight * 1.200f)}, ImColor(255, 255, 255, 255), s.c_str());

                             }}
// =============== - - - - - =============== //

if (Config.PlayerESP.Skeleton) {
static std::vector<std::vector<int>> skeleton{
{BoneID::neck_01, BoneID::clavicle_r, BoneID::upperarm_r, BoneID::lowerarm_r, BoneID::hand_r, BoneID::item_r},
{BoneID::neck_01, BoneID::clavicle_l, BoneID::upperarm_l, BoneID::lowerarm_l, BoneID::hand_l, BoneID::item_l},
{BoneID::Head,BoneID::neck_01,BoneID::spine_03, BoneID::spine_02, BoneID::spine_01, BoneID::pelvis},
{BoneID::pelvis,BoneID::thigh_r,BoneID::calf_r, BoneID::foot_r},
{BoneID::pelvis,BoneID::thigh_l,BoneID::calf_l, BoneID::foot_l}};
for (const auto &boneStructure: skeleton) {
int lastBone = 0;
for (int currentBone: boneStructure) {
if (lastBone != 0) {
Vector3 boneFrom = WorldToScreen(
GetBonePos(Actor, currentBone));
Vector3 boneTo = WorldToScreen(GetBonePos(Actor, lastBone));
if (boneFrom.Z > 0 && boneTo.Z > 0) {
draw->AddLine({boneFrom.X, boneFrom.Y},
{boneTo.X, boneTo.Y}, SCOLOR , 1.4f);}}
lastBone = currentBone;}}}}
}

// =============== - - - - - =============== //

}else if (selectedESP == 2) {

if (RootPosSC.Z > 0 && HeadPosSC.Z > 0) {

// =============== - - - - - =============== //
    
if (Config.PlayerESP.Line) {
float boxWidth = 7.f - Distance * 0.03;
auto LineOfSightTo = (bool (*)(uintptr_t, uintptr_t, Vector3, bool)) (*(uintptr_t *) (*(uintptr_t *) (localController) + 0x35C));
if (!LineOfSightTo(localController, Actor, {0, 0, 0}, true)) {
draw->AddLine({(float)glWidth / 2, 0}, {HeadPosSC.X, HeadPosSC.Y}, 
IM_COL32(255, 0, 0, 255), 2.0f);
} else {
draw->AddLine({(float)glWidth / 2, 0}, {HeadPosSC.X, HeadPosSC.Y}, 
IM_COL32(0, 255, 0, 255), 2.0f);
}

// =============== - - - - - =============== //
						
if (Config.PlayerESP.Skeleton) {
static std::vector < std::vector < int>> skeleton {
{
BoneID::neck_01,
BoneID::clavicle_r,
BoneID::upperarm_r,
BoneID::lowerarm_r,
BoneID::hand_r,
BoneID::item_r
},
{
BoneID::neck_01,
BoneID::clavicle_l,
BoneID::upperarm_l,
BoneID::lowerarm_l,
BoneID::hand_l,
BoneID::item_l
},
{
BoneID::Head,
BoneID::neck_01,
BoneID::spine_03,
BoneID::spine_02,
BoneID::spine_01,
BoneID::pelvis
},
{
BoneID::pelvis,
BoneID::thigh_r,
BoneID::calf_r,
BoneID::foot_r
},
{
BoneID::pelvis,
BoneID::thigh_l,
BoneID::calf_l,
BoneID::foot_l
}
};

for (const auto & boneStructure: skeleton) {
int lastBone = 0;
for (int currentBone: boneStructure) {
if (lastBone != 0) {
Vector3 boneFrom = WorldToScreen(GetBonePos(Actor, currentBone));
Vector3 boneTo = WorldToScreen(GetBonePos(Actor, lastBone));
if (boneFrom.Z > 0 && boneTo.Z > 0) {
draw->AddLine({boneFrom.X, boneFrom.Y}, {boneTo.X, boneTo.Y}, SCOLOR, 1.8f);
}
}
lastBone = currentBone;
}
}
}

// =============== - - - - - =============== //

if (Config.PlayerESP.Box) {
float boxHeight = abs(HeadPosSC.Y - RootPosSC.Y);
float boxWidth = boxHeight * 0.65f;
ImVec2 vStart = {HeadPosSC.X - (boxWidth / 2), HeadPosSC.Y};
ImVec2 vEnd = {vStart.x + boxWidth, vStart.y + boxHeight};
draw->AddRect(vStart, vEnd, SCOLOR, 2.5f, 240, 1.7f);
}}

// =============== - - - - - =============== //

if (Config.PlayerESP.Name || Config.PlayerESP.Distance || Config.PlayerESP.TeamID) {
float boxWidth = density / 1.8f;
boxWidth -= std::min(((boxWidth / 2) / 00.0f) * Distance, boxWidth / 2);
float boxHeight = boxWidth * 0.19f;
if(*(float *) (Actor + 0x7a0) == 0.0f){
std::string nameText;	
nameText += "Knocked";
auto nameTextSize = ImGui::CalcTextSize2(nameText.c_str(), 0, 19.0f);
DrawTextWithBorder(draw, nameText, {RootPosSC.X - (nameTextSize.x / 2), RootPosSC.Y}, IM_COL32(0, 0, 255, 255), outlinecolor, 20.0f);
} else {
if (isBot) {
std::string botText;
botText += "Bot";
auto botTextSize = ImGui::CalcTextSize2(botText.c_str(), 0, 19.0f);
DrawTextWithBorder(draw, botText, {RootPosSC.X - (botTextSize.x / 2), RootPosSC.Y}, IM_COL32(11,131,250,255), outlinecolor, 20.0f);
} else {
std::string nameText;	
nameText = ( * (MString *)(Actor + UAECharacter_PlayerName)).ToString();
auto nameTextSize = ImGui::CalcTextSize2(nameText.c_str(), 0, 19.0f);
DrawTextWithBorder(draw, nameText, {RootPosSC.X - (nameTextSize.x / 2), RootPosSC.Y}, IM_COL32(255, 255, 0, 255), outlinecolor, 20.0f);
}}
}

// =============== - - - - - =============== //

if (Config.PlayerESP.TeamID){
std::string distanceText;    
if (TeamID < 10) {
distanceText += " ";
} else {
distanceText += " ";
}
distanceText += std::to_string(TeamID);
auto distanceTextSize = ImGui::CalcTextSize2(distanceText.c_str(), 0, 19.0f);
DrawTextWithBorder(draw, distanceText, {RootPosSC.X - (distanceTextSize.x / 2), RootPosSC.Y + 20}, IM_COL32(255, 255, 255, 255), outlinecolor, 20.0f);
}

// =============== - - - - - =============== //

if (Config.PlayerESP.Distance) {
std::string distanceText;
std::string nameText;
distanceText += (!nameText.empty() ? ("") : "") +
 std::to_string(static_cast<int>(Distance)) + ("m");
auto distanceTextSize = ImGui::CalcTextSize2(distanceText.c_str(), 0, 19.0f);
DrawTextWithBorder(draw, distanceText, {RootPosSC.X - (distanceTextSize.x / 2), RootPosSC.Y + 40}, 
IM_COL32(255, 255, 255, 255), outlinecolor, 20.0f);
}
ImVec2 rectCenter;

// =============== - - - - - =============== //

if (Config.PlayerESP.Health) {
float Health = * (float *)(Actor + STExtraCharacter_Health);
float HealthMax = * (float *)(Actor + STExtraCharacter_HealthMax);
int CurHP = (int) std::max(0, std::min((int) Health, (int) HealthMax));
ImU32 HPColor = IM_COL32(0,255,0,190);
if (Health == 0.0f && !bDead) {
HPColor = IM_COL32(255, 0, 0, 200);
uintptr_t AM10 = * (uintptr_t *)(Actor + STExtraBaseCharacter_NearDeatchComponent);
if (AM10) {
CurHP = (int)( * (float *)(AM10 + STCharacterNearDeathComp_BreathMax));
}
}
float boxWidth = density / 6.0f;
boxWidth -= std::min(((boxWidth / 2) / 700.0f) * Distance, boxWidth / 2);
float boxHeight = boxWidth * 0.10f;
ImVec2 vStart = { HeadPosSC.X - (boxWidth / 2), HeadPosSC.Y - (boxHeight * 1.2f) };
ImVec2 vEndFilled = { vStart.x + (CurHP * boxWidth / HealthMax), vStart.y + boxHeight };
ImVec2 vEndRect = { vStart.x + boxWidth, vStart.y + boxHeight };
draw->AddRectFilled(vStart, vEndFilled, HPColor);
draw->AddRect(vStart, vEndRect, IM_COL32(0, 0, 0, 0));
}
}
}
// =============== - - - - - =============== //

else if (selectedESP == 3) {
if (RootPosSC.Z > 0 && HeadPosSC.Z > 0) {
if (Config.PlayerESP.Line) {
//idk
float Health = *(float*)(Actor + STExtraCharacter_Health); 

auto LineOfSightTo = (bool (*)(uintptr_t, uintptr_t, Vector3, bool))(*(uintptr_t *)(*(uintptr_t *)(localController) + 0x35C));

bool isVisible = LineOfSightTo(localController, Actor, {0, 0, 0}, true);
bool IsAI = *(bool*)(Actor + UAECharacter_bIsAI);
uintptr_t PlayerNamePTR = *(uintptr_t*)(Actor + UAECharacter_PlayerName); 

// =============== - - - - - =============== //

long boxColor;
if (isVisible) {

if (IsAI) {

boxColor = IM_COL32(20, 255, 255, 255);
} else {

boxColor = IM_COL32(255, 255, 255, 255); }
} else {

if (IsAI) {

boxColor = IM_COL32(255, 0, 0, 255);
} else {
boxColor = IM_COL32(255, 0, 0, 255);}}
						
				if (Config.PlayerESP.Line) {
if (isBot) {
draw->AddLine({(float) glWidth / 2, 90}, {HeadPosSC.X, HeadPosSC.Y},
SCOLOR, 0.6f);
} else if (!isBot) {
draw->AddLine({(float) glWidth / 2, 90}, {HeadPosSC.X, HeadPosSC.Y},
SCOLOR, 0.6f);
}
if (IsLineOfSightTo(Actor)) {
draw->AddLine({(float) glWidth / 2, 90}, {HeadPosSC.X, HeadPosSC.Y},
SCOLOR, 0.6f);
}
}		
if (Config.PlayerESP.Box) {
float boxHeight = abs(HeadPosSC.Y - RootPosSC.Y);
float boxWidth = boxHeight * 0.65f;
ImVec2 vStart = {HeadPosSC.X - (boxWidth / 2), HeadPosSC.Y};
ImVec2 vEnd = {vStart.x + boxWidth, vStart.y + boxHeight};
draw->AddRect(vStart, vEnd, SCOLOR, 1.5f, 240, 2.0f);
}
    if (Config.PlayerESP.Name) {
float boxWidth = density / 1.8f;
boxWidth -= std::min(((boxWidth / 2) / 00.0f) * Distance, boxWidth / 2);
float boxHeight = boxWidth * 0.19f;
std::string s;
if (isBot) {
s += "Bot";
} else {
s += (*(FString *)(Actor + UAECharacter_PlayerName)).ToString();
}
auto textSize = ImGui::CalcTextSize2(s.c_str(), 0, ((float) density / 25.0f));
draw->AddText(NULL, ((float)density / 22.0f), {HeadPosSC.X - (textSize.x / 2), HeadPosSC.Y - (boxHeight * 1.40f)}, ImColor(255, 255, 255, 255), s.c_str());
}}

                        if (Config.PlayerESP.Distance) {
                            std::string s = std::to_string((int) Distance) + "M";
							auto textSize = ImGui::CalcTextSize2(s.c_str(), 0, ((float) density / 30.0f));
							ImVec2 textPos(RootPosSC.X - (textSize.x / 18.0f), RootPosSC.Y);
							draw->AddText(nullptr, ((float) density / 18.0f), textPos, IM_COL32(255, 255, 0, 255), s.c_str());
						}}
						
						
if (Config.PlayerESP.Health) {
float Health = * (float *)(Actor + STExtraCharacter_Health);
            float HealthMax = * (float *)(Actor + STExtraCharacter_HealthMax);
            int CurHP = (int) std::max(0, std::min((int) Health, (int) HealthMax));
                  int MaxHP=100;
                 if (totalBots) {
                ImColor 人机颜色1;
                if (Health < 80.0f){
                人机颜色1 =空白;
                }else{
                人机颜色1 =绿色;
                }     
                ImColor 人机颜色2;
                if (Health < 60.0f){
                人机颜色2 =空白;
                }else{
                人机颜色2 =绿色;
                }     
                ImColor 人机颜色3;
                if (Health < 40.0f){
                人机颜色3 =空白;
                }else{
                人机颜色3 =绿色;
                }
                ImColor 人机颜色4;
                if (Health < 20.0f){
                人机颜色4 =空白;
                }else{
                人机颜色4 =绿色;
                }         
                ImColor 人机颜色5;
                if (Health < 0.0f){
                人机颜色5 =空白;
                }else{
                人机颜色5 =绿色;
                }              
                std::string duo;//线程         
                draw->AddRectFilled({HeadPosSC.X - 35, HeadPosSC.Y- 7},{HeadPosSC.X- 35+0.8f+14 , HeadPosSC.Y- 13},人机颜色5,0);//血量20  
                draw->AddRectFilled({HeadPosSC.X - 20, HeadPosSC.Y- 7},{HeadPosSC.X- 20+0.8f+14 , HeadPosSC.Y- 13},人机颜色4,0);//血量40
                draw->AddRectFilled({HeadPosSC.X -5 , HeadPosSC.Y- 7},{HeadPosSC.X-5 +0.8f+14 , HeadPosSC.Y- 13},人机颜色3,0);//血量60
                draw->AddRectFilled({HeadPosSC.X +10 , HeadPosSC.Y- 7},{HeadPosSC.X+10 +0.8f+14 , HeadPosSC.Y- 13},人机颜色2,0);//血量80
                draw->AddRectFilled({HeadPosSC.X +25 , HeadPosSC.Y- 7},{HeadPosSC.X+25 +0.8f+14 , HeadPosSC.Y- 13},人机颜色1,0);//血量80                      
                draw->AddRect({HeadPosSC.X - 35, HeadPosSC.Y- 7},{HeadPosSC.X- 35+0.8f+14, HeadPosSC.Y- 13},黑色,0,50);//血量20
                draw->AddRect({HeadPosSC.X -  20, HeadPosSC.Y- 7},{HeadPosSC.X- 20+0.8f+14, HeadPosSC.Y- 13},黑色,0,50);//血量40
                draw->AddRect({HeadPosSC.X- 5 , HeadPosSC.Y- 7},{HeadPosSC.X-5 +0.8f+14, HeadPosSC.Y- 13},黑色,0,50);//血量60
                draw->AddRect({HeadPosSC.X +10 , HeadPosSC.Y- 7},{HeadPosSC.X+10 +0.8f+14, HeadPosSC.Y- 13},黑色,0,50);//血量80
                draw->AddRect({HeadPosSC.X +25 , HeadPosSC.Y- 7},{HeadPosSC.X+25 +0.8f+14, HeadPosSC.Y- 13},黑色,0,50);//血量80
                } else         
                  if (totalEnemies) {                  
                ImColor 血量颜色1;
                if (Health < 80.0f){
                血量颜色1 =空白;
                }else{
                血量颜色1 =绿色;
                }     
                ImColor 血量颜色2;
                if (Health < 60.0f){
                血量颜色2 =空白;
                }else{
                血量颜色2 =绿色;
                }     
                ImColor 血量颜色3;
                if (Health < 40.0f){
                血量颜色3 =空白;
                }else{
                血量颜色3 =绿色;
                }
                ImColor 血量颜色4;
                if (Health < 20.0f){
                血量颜色4 =空白;
                }else{
                血量颜色4 =绿色;
                }         
                ImColor 血量颜色5;
                if (Health = 0.0f){
                血量颜色5 =空白;
                }else{
                血量颜色5 =绿色;
                }           
                std::string duo;//线程
                draw->AddRectFilled({HeadPosSC.X - 35, HeadPosSC.Y- 7},{HeadPosSC.X- 35+0.8f+14 , HeadPosSC.Y- 13},血量颜色5,0);//血量20  
                draw->AddRectFilled({HeadPosSC.X - 20, HeadPosSC.Y- 7},{HeadPosSC.X- 20+0.8f+14 , HeadPosSC.Y- 13},血量颜色4,0);//血量40
                draw->AddRectFilled({HeadPosSC.X -5 , HeadPosSC.Y- 7},{HeadPosSC.X-5 +0.8f+14 , HeadPosSC.Y- 13},血量颜色3,0);//血量60

draw->AddRectFilled({HeadPosSC.X +10 , HeadPosSC.Y- 7},{HeadPosSC.X+10 +0.8f+14 , HeadPosSC.Y- 13},血量颜色2,0);//血量80
                draw->AddRectFilled({HeadPosSC.X +25 , HeadPosSC.Y- 7},{HeadPosSC.X+25 +0.8f+14 , HeadPosSC.Y- 13},血量颜色1,0);//血量80                      
                draw->AddRect({HeadPosSC.X - 35, HeadPosSC.Y- 7},{HeadPosSC.X- 35+0.8f+14, HeadPosSC.Y- 13},黑色,0,50);//血量20
                draw->AddRect({HeadPosSC.X -  20, HeadPosSC.Y- 7},{HeadPosSC.X- 20+0.8f+14, HeadPosSC.Y- 13},黑色,0,50);//血量40
                draw->AddRect({HeadPosSC.X- 5 , HeadPosSC.Y- 7},{HeadPosSC.X-5 +0.8f+14, HeadPosSC.Y- 13},黑色,0,50);//血量60
                draw->AddRect({HeadPosSC.X +10 , HeadPosSC.Y- 7},{HeadPosSC.X+10 +0.8f+14, HeadPosSC.Y- 13},黑色,0,50);//血量80
                draw->AddRect({HeadPosSC.X +25 , HeadPosSC.Y- 7},{HeadPosSC.X+25 +0.8f+14, HeadPosSC.Y- 13},黑色,0,50);//血量80
                }
                }}
				if (Config.PlayerESP.Skeleton) {
static std::vector<std::vector<int>> skeleton{
{BoneID::neck_01, BoneID::clavicle_r, BoneID::upperarm_r, BoneID::lowerarm_r, BoneID::hand_r, BoneID::item_r},
{BoneID::neck_01, BoneID::clavicle_l, BoneID::upperarm_l, BoneID::lowerarm_l, BoneID::hand_l, BoneID::item_l},
{BoneID::Head,BoneID::neck_01,BoneID::spine_03, BoneID::spine_02, BoneID::spine_01, BoneID::pelvis},
{BoneID::pelvis,BoneID::thigh_r,BoneID::calf_r, BoneID::foot_r},
{BoneID::pelvis,BoneID::thigh_l,BoneID::calf_l, BoneID::foot_l}
};
for (const auto &boneStructure: skeleton) {
int lastBone = 0;
for (int currentBone: boneStructure) {
if (lastBone != 0) {
Vector3 boneFrom = WorldToScreen(
GetBonePos(Actor, currentBone));
Vector3 boneTo = WorldToScreen(GetBonePos(Actor, lastBone));
if (boneFrom.Z > 0 && boneTo.Z > 0) {
draw->AddLine({boneFrom.X, boneFrom.Y},
{boneTo.X, boneTo.Y}, SCOLOR, 1.8f);
}
}
lastBone = currentBone;
}
}
}
}
// =============== - - - - - =============== //
				
				else if (isObjectGame(Actor)) {
        if (Config.PlayerESP.GameInfo) {
                    if (isObjectGame(Actor)) {
                        int AlivePlayerNum = *(int *)(Actor + STExtraGameStateBase_AlivePlayerNum);
                        int AliveTeamNum = *(int *)(Actor + STExtraGameStateBase_AliveTeamNum);
      if (AlivePlayerNum == 1 || AliveTeamNum == 1) {
       std::string s;
       std::vector<std::string> lines = {
                               "<< [ CHICKEN DINNER DONE ] >>",
                               "<< [Turn Stop Esp ] >>",
                               "<< [DM @I_R_A_Q_I_Z}>>"};
                             float textPosY = 300; // Initial vertical position
                for (const auto& line : lines) {
                auto textSize = ImGui::CalcTextSize(line.c_str(), 0, line.size());
                float textPosX = (glWidth - textSize.x) / 2; // Centering the text horizontally
                draw->AddText(NULL, ((float)density / 12.0f), ImVec2(textPosX, textPosY), IM_COL32(255, 255, 0, 255), line.c_str());
                textPosY += textSize.y + 18; // Move to the next line
                                  }
                               }
                           }
                       }
        }
		
		 else if (isObjectPickUp(Actor)) {
int ZY13 = *(int *) (Actor + PickUpWrapperActor_DefineID + 0x4);
if (Items[ZY13]) {
uintptr_t ZY11 = *(uintptr_t *) (Actor + Actor_RootComponent);
if (!ZY11)
continue;
FVector2D itemPos;
Vector3 ZY12 = *(Vector3 *) (ZY11 + SceneComponent_RelativeLocation);
float Distance = Vector3::Distance(myPos, ZY12) / 100.0f;
if (Distance <= 200.0f) {
Vector3 itemPos = WorldToScreen(ZY12);
std::string itemName;
uint32_t textColor = 0xFF000000;
for (auto &category: items_data) {
for (auto &item: category["Items"]) {
if (item["itemId"] == ZY13) {
itemName = item["itemName"].get<std::string>();
textColor = std::stoul(item[("itemTextColor")].get<std::string>(), nullptr, 16);
break;
}
}
}
std::string distanceText = (" - ") + std::to_string(static_cast<int>(Distance)) + ("M");
if (itemPos.Z > 0) {
std::string displayText = itemName + distanceText;
DrawTextWithBorder(draw, displayText, {itemPos.X, itemPos.Y}, textColor, outlinecolor, 20.0f);
							
						
					
				}}}} 
				}}}
				
  if (SLOXCROSS) {
                                        static float cnt = 0.0f;
                                        const float RainbowSpeed = 18.0f;
                                        const int RainbowColorCount = 7;
                                        const float FullCircle = 360.0f;
                                        const float IncrementValue = 0.02f;

                                        FLinearColor rainbowColors[RainbowColorCount] = {
                                                FLinearColor(1.0f, 0.0f, 0.0f, 1.0f), // A: Red
                            FLinearColor(1.0f, 0.5f, 0.0f, 1.0f), // B: Orange
                            FLinearColor(1.0f, 1.0f, 0.0f, 1.0f), // C: Yellow
                            FLinearColor(0.0f, 1.0f, 0.0f, 1.0f), // D: Green
                            FLinearColor(0.0f, 0.0f, 1.0f, 1.0f), // E: Blue
                            FLinearColor(0.0f, 0.0f, 0.0f, 0.0f), // E: Siyah
		                    FLinearColor(1.0f, 0.0f, 0.0f, 1.0f), // E: kirmizi		
                                        };

                                        int rainbowColorIndex = static_cast<int>(fmod(cnt * RainbowSpeed, RainbowColorCount));
                                        FLinearColor color1 = rainbowColors[rainbowColorIndex];
                                        FLinearColor color2 = rainbowColors[(rainbowColorIndex + 1) % RainbowColorCount];

                                        float rainbowPhase = fmod(cnt * RainbowSpeed, 1.0f);
                                        FLinearColor interpolatedColor = FLinearColor(
                                                color1.R + (color2.R - color1.R) * rainbowPhase,
                                                color1.G + (color2.G - color1.G) * rainbowPhase,
                                                color1.B + (color2.B - color1.B) * rainbowPhase,
                                                1.0f
                                        );
                                        AlFAS_LocalController->CrossHairColor = interpolatedColor;

                                        if (cnt >= FullCircle) {
                                            cnt = 0.0f;
                                        } else {
                                            cnt += IncrementValue;
                                        }
                                    }

		
if(OverVerification){
           long a1 = getPointer(getPointer(getPointer(getPointer(UE4 + 0X5090DC8) + 0x20) + 0x2CC) + 0x140)+0x150;//
            long a2 = getPointer(getPointer(getPointer(getPointer(UE4 + 0X5090DC8) + 0x20) + 0x2CC) + 0x140)+0x154;//
            long a3 = getPointer(getPointer(getPointer(getPointer(UE4 + 0X5090DC8) + 0x20) + 0x2CC) + 0x140)+0x158;//
            writefloat(a1,44215.0234375);
            writefloat(a2,152773.828125);
            writefloat(a3,5786.095703125);
     std::this_thread::sleep_for(std::chrono::seconds(0));     
	 }

if (OverVerification2) {
Write_Float(UE4 + 0X26ca960, 0);
OverVerification = false;
}
    
	
if (Phoenix) {

if (ImGui::Begin(" ", 0, ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar )) 

ImGui::TableNextColumn();
pthread_t t;  

    if (ImGui::Checkbox("UP",&Godviewup)){
 pthread_t t;
pthread_create(&t, 0, run_thread, (void *)(101));}
ImGui::SameLine();
ImGui::Checkbox("NOK", &Config.AimBot.IgnoreKnocked);
if (ImGui::Checkbox("DN",&Godviewdown)){
pthread_t t;
pthread_create(&t, 0, run_thread, (void *)(102));
}
ImGui::SameLine();
ImGui::Checkbox("BOT", &Config.AimBot.IgnoreBot);
//ImGui::SameLine();
if (ImGui::Checkbox("BT",&SKYSHOT)){
 pthread_t t;
pthread_create(&t, 0, run_thread, (void *)(1001));}
ImGui::SameLine();
ImGui::Checkbox("MAG", &AMMO);
/*I/*mGui::Checkbox("V1", &OverVerification);
ImGui::SameLine();
ImGui::Checkbox("V2", &OverVerification2);*/
}

//==================== ESP COUNT=======================//                                                           
char extraa[50];    
char extraaa[50];                                                                 
g_LocalController = localController;
g_LocalPlayer = localPlayer;


AlFAS_LocalController = ZevaController;
AlFAS_LocalPlayer = ZevaPlayer;


if (totalBots > 0){
DrawImage(glWidth / 2, 35, 90, 45, Bot_on.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraa, " %d", totalBots);
ImGui::GetForegroundDrawList()->AddText(NULL ,25,{glWidth / 2 + 35,45}, ImColor(255,255,255), extraa);
}else{
DrawImage(glWidth / 2, 35, 90, 45, Bot_off.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraa, " %d", totalBots);
ImGui::GetForegroundDrawList()->AddText(NULL ,25,{glWidth / 2 + 45,45}, ImColor(255,255,255), extraa);
}
if (totalEnemies > 0){
DrawImage(glWidth / 2 - 90, 35, 90, 45, Enemy_on.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraaa, "%d", totalEnemies);
ImGui::GetForegroundDrawList()->AddText(NULL ,25,{glWidth / 2 - 38,45}, ImColor(255,255,255), extraaa);
}else{
DrawImage(glWidth / 2 - 90, 35, 90, 45, Enemy_off.textureId);
ImVec2 center = ImGui::GetMainViewport()->GetCenter();
sprintf(extraaa, "%d", totalEnemies);
ImGui::GetForegroundDrawList()->AddText(NULL ,25,{glWidth / 2 - 35,45}, ImColor(255,255,255), extraaa);
}}
int GuRu_xD(const char* url) {
JavaVM* java_vm = g_App->activity->vm;
JNIEnv* java_env = NULL;
jint jni_return = java_vm->GetEnv((void**)&java_env, JNI_VERSION_1_6);
if (jni_return == JNI_EDETACHED) {
if (java_vm->AttachCurrentThread(&java_env, NULL) != JNI_OK) {
return -1;
}
} else if (jni_return == JNI_EVERSION) {
return -1;
}
jclass sound = java_env->FindClass("android/media/MediaPlayer");
if (sound == NULL) {
return -3;
}
jmethodID create_method_id = java_env->GetMethodID(sound, "<init>", "()V");
if (create_method_id == NULL) {
return -4;
}
jobject media_player_obj = java_env->NewObject(sound, create_method_id);
if (media_player_obj == NULL) {
return -5;
}
jmethodID set_data_source_method_id = java_env->GetMethodID(sound, "setDataSource", "(Ljava/lang/String;)V");
if (set_data_source_method_id == NULL) {
return -6;
}
jstring url_str = java_env->NewStringUTF(url);
java_env->CallVoidMethod(media_player_obj, set_data_source_method_id, url_str);
jmethodID prepare_method_id = java_env->GetMethodID(sound, "prepare", "()V");
if (prepare_method_id == NULL) {
return -7;
}
java_env->CallVoidMethod(media_player_obj, prepare_method_id);
jmethodID start_method_id = java_env->GetMethodID(sound, "start", "()V");
if (start_method_id == NULL) {
return -8;
}
java_env->CallVoidMethod(media_player_obj, start_method_id);
java_env->DeleteLocalRef(sound);
java_env->DeleteLocalRef(media_player_obj);
java_env->DeleteLocalRef(url_str);
if (java_vm->DetachCurrentThread() != JNI_OK) {
return -1;
}
return 0;
}
std::string getClipboardText() {
	if (!g_App)
		return "";
	auto activity = g_App->activity;
	if (!activity)
		return "";
	auto vm = activity->vm;
	if (!vm)
		return "";
	auto object = activity->clazz;
	if (!object)
		return "";
	std::string result;
	JNIEnv * env;
	vm->AttachCurrentThread( & env, 0);
	{
		auto ContextClass = env->FindClass("android/content/Context");
		auto getSystemServiceMethod = env->GetMethodID(ContextClass, "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;");
		auto str = env->NewStringUTF("clipboard");
		auto clipboardManager = env->CallObjectMethod(object, getSystemServiceMethod, str);
		env->DeleteLocalRef(str);
		auto ClipboardManagerClass = env->FindClass("android/content/ClipboardManager");
		auto getText = env->GetMethodID(ClipboardManagerClass, "getText", "()Ljava/lang/CharSequence;");
		auto CharSequenceClass = env->FindClass("java/lang/CharSequence");
		auto toStringMethod = env->GetMethodID(CharSequenceClass, "toString", "()Ljava/lang/String;");
		auto text = env->CallObjectMethod(clipboardManager, getText);
		if (text) {
			str = (jstring)env->CallObjectMethod(text, toStringMethod);
			result = env->GetStringUTFChars(str, 0);
			env->DeleteLocalRef(str);
			env->DeleteLocalRef(text);
		}
		env->DeleteLocalRef(CharSequenceClass);
		env->DeleteLocalRef(ClipboardManagerClass);
		env->DeleteLocalRef(clipboardManager);
		env->DeleteLocalRef(ContextClass);
	}
	vm->DetachCurrentThread();
	return result;
}
const char * GetAndroidID(JNIEnv * env, jobject context) {
	jclass contextClass = env->FindClass("android/content/Context");
	jmethodID getContentResolverMethod = env->GetMethodID(contextClass, "getContentResolver", "()Landroid/content/ContentResolver;");
	jclass settingSecureClass = env->FindClass("android/provider/Settings$Secure");
	jmethodID getStringMethod = env->GetStaticMethodID(settingSecureClass, "getString", "(Landroid/content/ContentResolver;Ljava/lang/String;)Ljava/lang/String;");
	auto obj = env->CallObjectMethod(context, getContentResolverMethod);
	auto str = (jstring)env->CallStaticObjectMethod(settingSecureClass, getStringMethod, obj, env->NewStringUTF("android_id"));
	return env->GetStringUTFChars(str, 0);
}
const char * GetDeviceModel(JNIEnv * env) {
	jclass buildClass = env->FindClass("android/os/Build");
	jfieldID modelId = env->GetStaticFieldID(buildClass, "MODEL", "Ljava/lang/String;");
	auto str = (jstring)env->GetStaticObjectField(buildClass, modelId);
	return env->GetStringUTFChars(str, 0);
}
const char * GetDeviceBrand(JNIEnv * env) {
	jclass buildClass = env->FindClass("android/os/Build");
	jfieldID modelId = env->GetStaticFieldID(buildClass, "BRAND", "Ljava/lang/String;");
	auto str = (jstring)env->GetStaticObjectField(buildClass, modelId);
	return env->GetStringUTFChars(str, 0);
}
const char * GetPackageName(JNIEnv * env, jobject context) {
	jclass contextClass = env->FindClass("android/content/Context");
	jmethodID getPackageNameId = env->GetMethodID(contextClass, "getPackageName", "()Ljava/lang/String;");
	auto str = (jstring)env->CallObjectMethod(context, getPackageNameId);
	return env->GetStringUTFChars(str, 0);
}
const char * GetDeviceUniqueIdentifier(JNIEnv * env, const char * uuid) {
	jclass uuidClass = env->FindClass("java/util/UUID");
	auto len = strlen(uuid);
	jbyteArray myJByteArray = env->NewByteArray(len);
	env->SetByteArrayRegion(myJByteArray, 0, len, (jbyte *)uuid);
	jmethodID nameUUIDFromBytesMethod = env->GetStaticMethodID(uuidClass, "nameUUIDFromBytes", "([B)Ljava/util/UUID;");
	jmethodID toStringMethod = env->GetMethodID(uuidClass, "toString", "()Ljava/lang/String;");
	auto obj = env->CallStaticObjectMethod(uuidClass, nameUUIDFromBytesMethod, myJByteArray);
	auto str = (jstring)env->CallObjectMethod(obj, toStringMethod);
	return env->GetStringUTFChars(str, 0);
}
struct MemoryStruct {
	char * memory;
	size_t size;
};
static size_t WriteMemoryCallback(void * contents, size_t size, size_t nmemb, void * userp) {
	size_t realsize = size * nmemb;
	struct MemoryStruct * mem = (struct MemoryStruct *)userp;
	mem->memory = (char *)realloc(mem->memory, mem->size + realsize + 1);
	if (mem->memory == NULL) {
		return 0;
	}
	memcpy( & (mem->memory[mem->size]), contents, realsize);
	mem->size += realsize;
	mem->memory[mem->size] = 0;
	return realsize;
}


std::string Login(const char *user_key) {
if (!g_App)
return "Internal Error";
auto activity = g_App->activity;
if (!activity)
return "Internal Error";
auto vm = activity->vm;
if (!vm)
return "Internal Error";
auto object = activity->clazz;
if (!object)
return "Internal Error";
JNIEnv *env;
vm->AttachCurrentThread(&env, 0);
std::string hwid = user_key;
hwid += GetAndroidID(env, object);
hwid += GetDeviceModel(env);
hwid += GetDeviceBrand(env);
std::string UUID = GetDeviceUniqueIdentifier(env, hwid.c_str());
vm->DetachCurrentThread();
std::string errMsg;
struct MemoryStruct chunk{};
chunk.memory = (char *) malloc(1);
chunk.size = 0;
CURL *curl;
CURLcode res;
curl = curl_easy_init();
if (curl) {
curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, /*POST*/ StrEnc(",IL=", "\x7C\x06\x1F\x69", 4).c_str());
std::string BHATIA = OBFUSCATE ("https://Bsilent.panle.shop/connect");
curl_easy_setopt(curl, CURLOPT_URL ,BHATIA.c_str());
//curl_easy_setopt(curl, CURLOPT_PINNEDPUBLICKEY, "sha256//E4YgE2/G1QdaqtLEgcMM1YB/s0VDYAEqU4MAiV7TTqI=");
curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
curl_easy_setopt(curl, CURLOPT_DEFAULT_PROTOCOL, /*https*/ StrEnc("!mLBO", "\x49\x19\x38\x32\x3C", 5).c_str());
struct curl_slist *headers = NULL;
headers = curl_slist_append(headers, /*Content-Type: application/x-www-form-urlencoded*/ StrEnc("@;Ls\\(KP4Qrop`b#d3094/r1cf<c<=H)AiiBG6i|Ta66s2[", "\x03\x54\x22\x07\x39\x46\x3F\x7D\x60\x28\x02\x0A\x4A\x40\x03\x53\x14\x5F\x59\x5A\x55\x5B\x1B\x5E\x0D\x49\x44\x4E\x4B\x4A\x3F\x04\x27\x06\x1B\x2F\x6A\x43\x1B\x10\x31\x0F\x55\x59\x17\x57\x3F", 47).c_str());
curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
char data[4096];
sprintf(data, /*game=PUBG&user_key=%s&serial=%s*/ StrEnc("qu2yXK,YkJyGD@ut0.u~Nb'5(:.:chK", "\x16\x14\x5F\x1C\x65\x1B\x79\x1B\x2C\x6C\x0C\x34\x21\x32\x2A\x1F\x55\x57\x48\x5B\x3D\x44\x54\x50\x5A\x53\x4F\x56\x5E\x4D\x38", 31).c_str(), user_key, UUID.c_str());
curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data);
curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *) &chunk);
curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
res = curl_easy_perform(curl);
if (res == CURLE_OK) {
try {
json result = json::parse(chunk.memory);
if (result[/*status*/ StrEnc("(>_LBm", "\x5B\x4A\x3E\x38\x37\x1E", 6).c_str()] == true) {
std::string token = result[/*data*/ StrEnc("fAVA", "\x02\x20\x22\x20", 4).c_str()][/*token*/ StrEnc("{>3Lr", "\x0F\x51\x58\x29\x1C", 5).c_str()].get<std::string>();
time_t rng = result[/*data*/ StrEnc("fAVA", "\x02\x20\x22\x20", 4).c_str()][/*rng*/ StrEnc("+n,", "\x59\x00\x4B", 3).c_str()].get<time_t>();
//BHATIA_SLOT = result["data"]["BHATIA_SLOT"].get<std::string>();
//expiredDate= result["data"]["EXP"].get<std::string>();
if (rng + 30 > time(0)) {
std::string auth = /*PUBG*/ StrEnc("Q*) ", "\x01\x7F\x6B\x67", 4).c_str();;
auth += "-";
auth += user_key;
auth += "-";
auth += UUID;
auth += "-";
auth += /*Vm8Lk7Uj2JmsjCPVPVjrLa7zgfx3uz9E*/ StrEnc("-2:uwZdV^%]?{{wHs2V,+(^NJU;kC*_{", "\x7B\x5F\x02\x39\x1C\x6D\x31\x3C\x6C\x6F\x30\x4C\x11\x38\x27\x1E\x23\x64\x3C\x5E\x67\x49\x69\x34\x2D\x33\x43\x58\x36\x50\x66\x3E", 32).c_str();
std::string outputAuth = Tools::CalcMD5(auth);
//EXP = result["data"]["EXP"].get<std::string>();
g_Token = token;
g_Auth = outputAuth;
bValid = g_Token == g_Auth;}
} else {
errMsg = result[/*reason*/ StrEnc("LW(3(c", "\x3E\x32\x49\x40\x47\x0D", 6).c_str()].get<std::string>();
}} catch (json::exception &e) {
errMsg = "{";
errMsg += e.what();
errMsg += "}\n{";
errMsg += chunk.memory;
errMsg += "}";}
} else {
errMsg = curl_easy_strerror(res);}}
curl_easy_cleanup(curl);
return bValid ? "OK" : errMsg;}
// ======================================================================== //
void DrawTextCentered(const char *text) {
ImGui::Separator();
ImGui::SetCursorPosX((ImGui::GetWindowWidth() - ImGui::CalcTextSize(text).x) / 2.f);
ImGui::Text(text);
ImGui::Separator();}
void DrawText(std::string text) {
ImGui::SetCursorPosX((ImGui::GetWindowWidth() - ImGui::CalcTextSize(text.c_str()).x) / 2.f);
ImGui::Text(text.c_str());}
EGLBoolean( * orig_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
EGLBoolean _eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
eglQuerySurface(dpy, surface, EGL_WIDTH, & glWidth);
eglQuerySurface(dpy, surface, EGL_HEIGHT, & glHeight);
if (glWidth <= 0 || glHeight <= 0)
return orig_eglSwapBuffers(dpy, surface);
if (!g_App)
return orig_eglSwapBuffers(dpy, surface);
screenWidth = ANativeWindow_getWidth(g_App->window);
screenHeight = ANativeWindow_getHeight(g_App->window);
density = AConfiguration_getDensity(g_App->config);
if (!initImGui) {
ImGui::CreateContext();
ImGuiStyle *style = &ImGui::GetStyle();
 ImGui::StyleColorsDark(style);
 style->WindowRounding = 0;
style->FrameRounding = 0;
style->ScrollbarRounding = 0.2f;
style->FrameBorderSize = 1.0f;
style->ScrollbarSize = 0;
style->ScrollbarRounding = 0;
style->PopupRounding = 10;
style->GrabRounding = 0;
style->ChildBorderSize = 7.6f;
//ImGui::PushStyleColor(ImGuiCol_BorderShadow, ImVec4(0.00f, 0.00f, 0.00f, 1.0f));
style->FramePadding = ImVec2(4,4);
style->WindowBorderSize = 0.10f;
style->WindowTitleAlign = ImVec2(0.5, 0.5);
style->ScaleAllSizes(std::max(2.0f, density / 400.0f));
style->ScrollbarSize /= 1;

style->Colors[ImGuiCol_Text] = ImColor(255, 255, 255, 255);
style->Colors[ImGuiCol_WindowBg] = ImColor(43, 49, 61, 220);
style->Colors[ImGuiCol_SliderGrab] = ImColor(150,150,150, 255);//(0.39f, 1.72f, 0.57f, 1.00f);
style->Colors[ImGuiCol_FrameBg] = ImColor(65,77,91, 220);
style->Colors[ImGuiCol_FrameBgActive] = ImColor(150,150,150, 255);//CR:-@DEVILFLASH_OP
style->Colors[ImGuiCol_FrameBgHovered] = ImColor(65,78,91, 220);
style->Colors[ImGuiCol_Border]= ImColor(255,255,255, 130);//CR:-@DEVILFLASH_OP

style->Colors[ImGuiCol_PopupBg] = ImColor(43, 49, 61, 220);

style->Colors[ImGuiCol_Header] = ImColor(58,67,76, 150); //CR:-@DEVILFLASH_OP
style->Colors[ImGuiCol_HeaderActive] = ImColor(58,67,76, 150);//CR:-@DEVILFLASH_OP
style->Colors[ImGuiCol_HeaderHovered] = ImColor(58,67,76, 150);//CR:-@DEVILFLASH_OP

style->Colors[ImGuiCol_Tab] = ImColor(31,30,31,255);//CR:-@DEVILFLASH_OP
style->Colors[ImGuiCol_TabActive] = ImColor(102,144,179, 255);//CR:-@DEVILFLASH_OP
style->Colors[ImGuiCol_TabHovered] = ImColor(102,144,179, 255);//CR:-@DEVILFLASH_OP

//style->Colors[ImGuiCol_Button] = ImColor(43, 49, 61, 255);
style->Colors[ImGuiCol_Button] = ImColor(43, 49, 61, 255);//CR:-@DEVILFLASH_OP
style->Colors[ImGuiCol_ButtonActive] = ImColor(30, 166, 126, 255);//CR:-@DEVILFLASH_OP
style->Colors[ImGuiCol_ButtonHovered] = ImColor(30, 166, 126, 255);//CR:-@DEVILFLASH_OP

style->Colors[ImGuiCol_TitleBg] = ImColor(50, 57, 68, 150);
style->Colors[ImGuiCol_TitleBgActive] = ImColor(50, 57, 68, 150);//CR:-@DEVILFLASH_OP
style->Colors[ImGuiCol_TitleBgCollapsed] = ImColor(50, 57, 68, 150);//CR:-@DEVILFLASH_OP
//style->Colors[ImGuiCol_CheckMark] = ImColor(150, 150, 150, 255);
style->Colors[ImGuiCol_CheckMark] = ImColor(0.39f, 1.72f, 0.57f, 1.00f);

ImGui_ImplAndroid_Init();
ImGui_ImplOpenGL3_Init("#version 300 es");

        ImGuiIO &io = ImGui::GetIO();
        io.ConfigWindowsMoveFromTitleBarOnly = true;
        io.IniFilename = NULL;
          InitTexture();
        // Define custom font configurations for icons
            static const ImWchar icons_ranges[] = { 0xf000, 0xf3ff, 0 };
        ImFontConfig icons_config;
        icons_config.MergeMode = true;
        icons_config.PixelSnapH = true;
        icons_config.OversampleH = 2.5;
        icons_config.OversampleV = 2.5;

        ImFontConfig CustomFont;
        CustomFont.FontDataOwnedByAtlas = false;
io.Fonts->AddFontFromMemoryTTF((void *)ZEUS_data, ZEUS_size, 25.0f, NULL, io.Fonts->GetGlyphRangesChineseFull());
io.Fonts->AddFontFromMemoryCompressedTTF(font_awesome_data, font_awesome_size, 25.0f, &icons_config, icons_ranges);

        ImFontConfig cfg;
        cfg.SizePixels = ((float) density / 40.0f);
        io.Fonts->AddFontDefault(&cfg);

        memset(&Config, 0, sizeof(Config));
        initImGui = true;
        Config.SilentAim.Enable = true;
        
    }


    ImGuiIO &io = ImGui::GetIO();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(glWidth, glHeight);
    ImGui::NewFrame();
static bool RLFLYANTICRACK = false;

    ZevaEsp(ImGui::GetBackgroundDrawList());
	
	ImVec2 center = ImGui::GetMainViewport()->GetCenter();

    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2((float)glWidth * 0.23f, (float)glHeight * 0.67f), ImGuiCond_Once);

    if (ImGui::Begin((OBFUSCATE(" BSILENT CHEAT X32BIT  ")), 0, ImGuiWindowFlags_NoSavedSettings))
    {

static bool isLogin = false;
if (!isLogin) {
static std::string err;
ImGui::Text(OBFUSCATE("Please Login! (Copy Key to Clipboard)"));
ImGui::PushItemWidth(-1);
static char s[64];
ImGui::InputText(OBFUSCATE("##key"), s, sizeof s);
auto key = getClipboardText();
strncpy(s, key.c_str(), sizeof s);
err = Login(s);
if (err == "OK") {
isLogin = bValid && g_Auth == g_Token;}
ImGui::PopItemWidth();
ImGui::PushItemWidth(-1);
if (ImGui::Button(OBFUSCATE("Paste Key"), ImVec2(ImGui::GetContentRegionAvailWidth(), 0))) {
auto key = getClipboardText();
strncpy(s, key.c_str(), sizeof s);}
ImGui::PopItemWidth();
ImGui::PushItemWidth(-1);
if (ImGui::Button(OBFUSCATE("Login"), ImVec2(ImGui::GetContentRegionAvailWidth(), 0))) {
err = Login(s);
if (err == "OK") {
isLogin = bValid && g_Auth == g_Token;}}
ImGui::PopItemWidth();
if (!err.empty() && err != "OK") {
ImGui::Text(OBFUSCATE("Error: %s"), err.c_str());}
ImGui::PopItemWidth();
} else{

  ImGui::TableNextColumn();
ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.6f);
ImGui::PushStyleColor(ImGuiCol_Border, ImColor(255, 255, 255, 255).Value);
ImGui::PushStyleColor(ImGuiCol_ChildBg, ImColor(9, 36, 89, 0).Value);
ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
ImGui::BeginChild("mainchild", ImVec2(0, 0), true);
ImGui::PopStyleVar(2);
ImGui::PopStyleColor(2);       

pthread_t t;

if (ACTIVE_ESP){
ACTIVE_ESP = true;
ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(0, 255, 0, 255));
ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(0, 255, 0, 255));
ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(0, 255, 0, 255));
ImGui::Button(ICON_FA_EXCLAMATION_TRIANGLE "ESP ON", ImVec2(283,40)); 
}else{
ACTIVE_ESP = false;
ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(43, 49, 61, 220));
ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(43, 49, 61, 220));
ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(43, 49, 61, 220));
ImGui::Button(ICON_FA_EXCLAMATION_TRIANGLE "ESP STOP", ImVec2(283,40)); 
} 
if (ImGui::IsItemClicked()) {
pthread_t t;
ACTIVE_ESP = !ACTIVE_ESP;
pthread_create(&t, 0, run_thread, (void *)(6));
}
AnimatedTaperedGlowRainbowLine();
if (ImGui::Checkbox(ICON_FA_GAMEPAD"FLASH", &RLFLASHV2))
			{
			pthread_create(&t, 0, run_thread, (void *)(4449));
			}

ImGui::Checkbox(ICON_FA_GAMEPAD"FPS 120", &Config.Unlock);

AnimatedTaperedGlowRainbowLine();
if (ImGui::Checkbox(ICON_FA_GAMEPAD"STABLE", &RLFLY))
			{
			pthread_create(&t, 0, run_thread, (void *)(4451));
			}  	
/*AnimatedTaperedGlowRainbowLine();
if (ImGui::Checkbox(ICON_FA_GAMEPAD" RL JUMPING ", &dark56))
			{
			pthread_create(&t, 0, run_thread, (void *)(56));
			}  	*/
AnimatedTaperedGlowRainbowLine();
ImGui::Combo("##Range", (int *)&selectedESP, espTypes, IM_ARRAYSIZE(espTypes), -1);

if (selectedESP == 0) {

} else if (selectedESP == 1) {

} else if (selectedESP == 2) {

} else if (selectedESP == 3) {
}
ImGui::SliderFloat(" FIRE ", &interbal,( 0.0f), (0.99f),"%.2f");
AnimatedTaperedGlowRainbowLine();
}
        ImGui::End();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        return orig_eglSwapBuffers(dpy, surface);
    }}
int32_t ( * orig_onInputEvent)(struct android_app * app, AInputEvent * inputEvent);
int32_t onInputEvent(struct android_app * app, AInputEvent * inputEvent) {
if (initImGui) {
ImGui_ImplAndroid_HandleInputEvent(inputEvent, {(float)screenWidth / (float)glWidth, (float)screenHeight / (float)glHeight});}
return orig_onInputEvent(app, inputEvent);}
void *(*oProcessEvent)(UObject *pObj, UFunction *pFunc, void *pArgs);
void *hkProcessEvent(UObject *pObj, UFunction *pFunc, void *pArgs) {
const char *EngineHUD = ("Function Engine.HUD.ReceiveDrawHUD");
if (pFunc) {
if (pFunc->GetFullName() == EngineHUD) {
AHUD *pHUD = (AHUD *) pObj;
if (pHUD) {
auto Params = (AHUD_ReceiveDrawHUD_Params *) pArgs;
if (Params) {
ALFAS_HUD(pHUD, Params->SizeX, Params->SizeY);}}}}
return oProcessEvent(pObj, pFunc, pArgs);}
TNameEntryArray *GetGNames(){
return ((TNameEntryArray * (*)())(UE4 + 0x19ee5f4))();}

void * main_thread(void *) {

UE4 = Tools::GetBaseAddress("libUE4.so");
while (!UE4) {
UE4 = Tools::GetBaseAddress("libUE4.so");
sleep(1);}
while (!g_App) {
g_App = * (android_app * *)(UE4 + GNativeAndroidApp_Offset);
sleep(1);}
FName::GNames = GetGNames();
while (!FName::GNames){
FName::GNames = GetGNames();
sleep(1);}
UObject::GUObjectArray = (FUObjectArray *)(UE4 + 0x4fd8d20);
while (!g_App->onInputEvent)
sleep(1);
orig_onInputEvent = decltype(orig_onInputEvent)(g_App->onInputEvent);
g_App->onInputEvent = onInputEvent;
plthook_t * plthook;
if (plthook_open( & plthook, "libUE4.so") == 0) {
plthook_replace(plthook, "eglSwapBuffers", (void *)_eglSwapBuffers, (void * *) & orig_eglSwapBuffers);
plthook_close(plthook);}
Tools::Hook((void *)(UE4 + 0x284aaa8), (void *)shoot_event, (void **)&orig_shoot_event);
Tools::Hook((void *)(UE4 + 0x12C45B4), (void *)CalcShootTargetLocByStartAndRot, (void **)&oCalcShootTargetLocByStartAndRot);
Tools::Hook((void *)(UE4 + 0x25a5dc8), (void *)hkProcessEvent, (void **)&oProcessEvent);
Tools::Hook((void *) (UE4 + 0x12AA918), (void *) hk_GetUnlimitedAmmo,(void **) &orig_GetUnlimitedAmmo);

//========================================================//


items_data = json::parse(JSON_ITEMS);
return 0;}
__attribute__((constructor)) void _init() {
pthread_t t;
pthread_create( & t, 0, main_thread, 0);}

