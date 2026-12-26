// A new weapon: a pump-action shotgun with the stock SPAS-12 specs and the SPAS model. MOD, off by default ([pumpgun] Enable=1 in h2re.ini, read once at start).
//
// How it works (addresses and evidence: decomp/lab/<ADDR>):
//   Template   Every place that hands out a weapon finds its ZHM2ItemTemplateWeapon by name in the scene's WeaponsGroup with ZGROUP::FindGeom (0x004410E0).
//              When that lookup asks for kName and finds nothing, the SPAS template is copied with the engine's own ZGROUP::DuplicateInit (slot 0x1A8), so no
//              level file changes. ZItemTemplateWeapon::CopyData (0x00475360) skips the ZItemTemplate fields, the sounds and the weapon parts: copied here.
//   Pump       Operation = Manual: ZItemWeapon::ClassFrameUpdate (0x00477BF0) empties the chamber after each shot and ZHITMAN2 0x0051D6D0 starts a
//              ZActionChamberItem. The game has no chamber animation, so its Update (0x00485FA0) plays a slice of the SPAS reload animation for this weapon.
//   Reload     ZHitmanActionReloadItem::Update (0x00525550) plays the SPAS reload once. For this weapon the part before the rack is repeated per missing
//              shell, each one moving a round from the reserve into the gun, then the pump follows and the engine's ReloadWeapon (0x004859B0) finishes.
//   Last mag   ZHITMAN2::ControlWeapon (0x0051C7A0) only calls 0x0051D6D0 while there is reserve ammo, so the last magazine would never chamber: done here.
//   Names      The reload table lookup (0x005258C0 / 0x00525890) does not check for an unknown name and would crash; recoil (0x0051E7E0) and the inventory
//              menu (0x0054A280) also go by name. They see the SPAS name for the duration of the call.
//   Texts      ResourceCollection::Lookup (0x0042A870): paths with kName read the SPAS entry, except the display names and the type line.
//   Saves      A save stores the copied template by name but not its stats. After ZGeomBuffer::AttachGeoms (0x00427580) the stats are filled in again.
//              No copy is created while ZGeomBuffer::Load (0x00426D30) rebuilds the objects.
// A save that contains this weapon needs the mod to be enabled when it is loaded.
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "h2/hook.h"
#include "h2/ini.h"
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace {

// Must not contain, or be contained in, another template name: the engine compares some names with stristr.
const char kName[]  = "RiflePumpAction";
const char kDonor[] = "RifleFranchiSpas12";
const char kIni[]   = ".\\h2re.ini";

// A text resource is {type byte 1, text}; Lookup returns the address of the type byte (0x0042A790 tests and skips it).
const char kTextShort[] = "\x01" "SP12 Pump";
const char kTextLong[]  = "\x01" "SP12 Pump Shotgun";
const char kTextType[]  = "\x01" "Pump-action shotgun";

struct Config {
    int  giveKey = VK_F9, giveAtStart = 0, delayMs = 150, pumpMs = 690, fromMs = 200, toMs = 700, soundAtPct = 35;
    int  shells = 1, shellFromMs = 0, shellToMs = 330, shellMs = 400, shellReturnMs = 150, shellSoundAtPct = 60;
    char anim[64] = "Ub_Reload_Shotgun";
} g_cfg;
h2::IniWatch g_watch;
bool g_creating = false;     // inside CreateTemplate: its own lookups must not start another copy
bool g_loading  = false;     // inside ZGeomBuffer::Load

int IniInt(const char* key, int def, int lo, int hi) {
    const int v = static_cast<int>(GetPrivateProfileIntA("pumpgun", key, def, kIni));
    return v < lo ? lo : v > hi ? hi : v;
}
void LoadConfig() {
    g_cfg.giveKey     = IniInt("GiveKey", VK_F9, 0, 254);
    g_cfg.giveAtStart = IniInt("GiveAtStart", 0, 0, 1);
    g_cfg.delayMs     = IniInt("PumpDelayMs", 150, 0, 3000);
    g_cfg.pumpMs      = IniInt("PumpMs", 690, 50, 5000);
    g_cfg.fromMs      = IniInt("AnimFromMs", 200, 0, 20000);
    g_cfg.toMs        = IniInt("AnimToMs", 700, 0, 20000);
    g_cfg.soundAtPct  = IniInt("SoundAtPercent", 35, 0, 100);
    g_cfg.shells          = IniInt("ShellByShell", 1, 0, 1);
    g_cfg.shellFromMs     = IniInt("ShellFromMs", 0, 0, 20000);
    g_cfg.shellToMs       = IniInt("ShellToMs", 330, 0, 20000);
    g_cfg.shellMs         = IniInt("ShellMs", 400, 50, 5000);
    g_cfg.shellReturnMs   = IniInt("ShellReturnMs", 150, 0, 5000);
    g_cfg.shellSoundAtPct = IniInt("ShellSoundAtPercent", 60, 0, 100);
    GetPrivateProfileStringA("pumpgun", "Anim", "Ub_Reload_Shotgun", g_cfg.anim, sizeof g_cfg.anim, kIni);
    h2::Log("pumpgun: GiveKey=%d GiveAtStart=%d PumpDelayMs=%d PumpMs=%d Anim=%s %d..%d ms SoundAtPercent=%d", g_cfg.giveKey, g_cfg.giveAtStart, g_cfg.delayMs,
            g_cfg.pumpMs, g_cfg.anim, g_cfg.fromMs, g_cfg.toMs, g_cfg.soundAtPct);
    h2::Log("pumpgun: ShellByShell=%d ShellFromMs=%d ShellToMs=%d ShellMs=%d ShellReturnMs=%d ShellSoundAtPercent=%d", g_cfg.shells, g_cfg.shellFromMs, g_cfg.shellToMs,
            g_cfg.shellMs, g_cfg.shellReturnMs, g_cfg.shellSoundAtPct);
}

// ---- engine access ----
void* Sys() { return h2::gp(0x006A8C64); }                                 // g_pSysInterface
void* Db()  { return h2::rdp(Sys(), 0x98); }                               // the ZEngineDataBase
int   Now() { return h2::rd<int>(Sys(), 0x38); }                           // game time, 1024 per second
void* RefToPtr(uint32_t ref) { return ref ? h2::callThis<void*>(0x00424330, Db(), ref) : nullptr; }
uint32_t PtrToRef(void* geom) { return h2::callThis<uint32_t>(0x00424310, Db(), geom); }
bool IsKindOf(void* geom, uint32_t type) { return h2::vcall<bool>(geom, 0x1CC / 4, type); }
bool IsOurs(void* templ) {
    const char* n = templ ? static_cast<const char*>(h2::rdp(templ, 4)) : nullptr;
    return n && _stricmp(n, kName) == 0;
}
void* TemplateOf(void* item) { return h2::vcall<void*>(item, 0x2C4 / 4); } // ZItem::GetItemTemplate
bool IsOurWeapon(void* item) { return item && IsKindOf(item, 0x1007D2) && IsOurs(TemplateOf(item)); }

using FindGeom_t = void*(__thiscall*)(void*, const char*, void*);
FindGeom_t FindGeom_orig = nullptr;

void* WeaponsGroup() {
    void* com = h2::callThis<void*>(0x00422270, Db());                     // GetSceneCom
    if (!com) return nullptr;
    uint32_t ref = 0;
    h2::vcall<void>(com, 0x88 / 4, static_cast<const char*>("WeaponsGroup"), &ref);
    return RefToPtr(ref);
}

// ---- the template ----
void AddRefs(void* from, void* to) {                                       // REFTAB: slot 0x48 start, 0x50 next, 0x04 add
    if (!from || !to) return;
    int run[8] = {};
    h2::vcall<void>(from, 0x48 / 4, &run[0]);
    for (;;) {
        const uint32_t ref = h2::vcall<uint32_t>(from, 0x50 / 4, &run[0]);
        if (!run[0]) break;
        h2::vcall<void>(to, 0x04 / 4, ref);
    }
}
int RefCount(void* tab) { return tab ? h2::vcall<int>(tab, 0x14 / 4) : 0; }

void ApplySpecs(void* donor, void* t) {
    for (uintptr_t off : {0x5C, 0x60, 0x64, 0x68, 0x6C, 0x78}) h2::wr(t, off, h2::rd<uint32_t>(donor, off));   // ZItemTemplate: hands, size, picture, ...
    for (uintptr_t off = 0x84; off <= 0xB0; off += 4) h2::wr(t, off, h2::rd<uint32_t>(donor, off));            // sounds
    h2::wr(t, 0xE7, h2::rd<uint32_t>(donor, 0xE7));                        // weapon flash
    h2::wr(t, 0xEB, h2::rd<uint32_t>(donor, 0xEB));                        // sound set
    if (RefCount(h2::rdp(t, 0xE3)) == 0) AddRefs(h2::rdp(donor, 0xE3), h2::rdp(t, 0xE3));                      // weapon parts
    // Stock SPAS-12, in memory units (the reader stores 60 / shots per minute, and metres as centimetres).
    h2::wr<int32_t>(t, 0xB4, 1);                                           // Operation: Manual (the SPAS has 2, Semiauto)
    h2::wr<int32_t>(t, 0xB8, 6);                                           // Type: ShotGun, as the SPAS: same stance and handling
    h2::wr<int32_t>(t, 0xC0, 8);                                           // shots per magazine
    h2::wr<float>(t, 0xC4, 6000.0f);                                       // muzzle velocity 60 m/s
    h2::wr<float>(t, 0xC8, 2.0f);                                          // precision, degrees
    h2::wr<float>(t, 0xCC, 2500.0f);                                       // near range 25 m
    h2::wr<float>(t, 0xD0, 5000.0f);                                       // far range 50 m
    h2::wr<float>(t, 0xD4, 2.0f);                                          // damage multiplier
    h2::wr<float>(t, 0xD8, 2.0f);                                          // impact
    h2::wr<float>(t, 0xDC, 0.1f);                                          // seconds per shot (600 per minute); the pump sets the real pace
    h2::wr<int32_t>(t, 0xEF, 50);                                          // pitch change
}

void* CreateTemplate(void* group) {
    __try {
        void* donor = FindGeom_orig(group, kDonor, nullptr);
        if (!donor || !IsKindOf(donor, 0x1007D4)) { h2::Log("pumpgun: this scene has no %s template, weapon not available", kDonor); return nullptr; }
        if (!h2::rd<uint8_t>(Db(), 0xBAC)) { h2::Log("pumpgun: lookup before the scene runs, not created yet"); return nullptr; }     // ZEngineDataBase::RunTime
        void* t = h2::vcall<void*>(donor, 0x1A8 / 4, group, static_cast<const float*>(nullptr), static_cast<const float*>(nullptr), static_cast<void*>(nullptr),
                                   static_cast<const char*>(kName), static_cast<const char*>(nullptr), 1);
        if (!t) { h2::Log("pumpgun: DuplicateInit failed"); return nullptr; }
        ApplySpecs(donor, t);
        h2::Log("pumpgun: template created at %p (ref %08X) from %p, ammo types %d, parts %d", t, PtrToRef(t), donor, RefCount(h2::rdp(t, 0xBC)), RefCount(h2::rdp(t, 0xE3)));
        return t;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        h2::Log("pumpgun: exception %08X while creating the template", GetExceptionCode());
        return nullptr;
    }
}

void* __fastcall FindGeom_hook(void* self, void*, const char* name, void* startLink) {
    void* r = FindGeom_orig(self, name, startLink);
    if (r || !name || startLink || g_creating || g_loading || _stricmp(name, kName) != 0) return r;
    if (self != WeaponsGroup()) return r;
    g_creating = true;
    r = CreateTemplate(self);
    g_creating = false;
    return r;
}

// ---- saves ----
using Load_t = uint32_t(__thiscall*)(void*, void*);
Load_t GeomLoad_orig = nullptr, AttachGeoms_orig = nullptr;

uint32_t __fastcall GeomLoad_hook(void* self, void*, void* load) {
    g_loading = true;
    const uint32_t r = GeomLoad_orig(self, load);
    g_loading = false;
    return r;
}
void RepairAfterLoad() {
    __try {
        void* group = WeaponsGroup();
        void* t     = group ? FindGeom_orig(group, kName, nullptr) : nullptr;
        if (!t) return;                                                    // the save has no pump shotgun; the next lookup creates one
        void* donor = FindGeom_orig(group, kDonor, nullptr);
        if (!donor) { h2::Log("pumpgun: loaded template has no %s to copy from", kDonor); return; }
        if (RefCount(h2::rdp(t, 0xBC)) == 0) AddRefs(h2::rdp(donor, 0xBC), h2::rdp(t, 0xBC));       // ammo types
        h2::wr(t, 0xE0, h2::rd<uint8_t>(donor, 0xE0));                     // can fire projectiles
        h2::wr(t, 0xE1, h2::rd<uint8_t>(donor, 0xE1));                     // can hold magazines
        h2::wr(t, 0xE2, h2::rd<uint8_t>(donor, 0xE2));                     // scope
        ApplySpecs(donor, t);
        h2::Log("pumpgun: template from the save filled in again (%p, ammo types %d)", t, RefCount(h2::rdp(t, 0xBC)));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        h2::Log("pumpgun: exception %08X after loading a save", GetExceptionCode());
    }
}
uint32_t __fastcall AttachGeoms_hook(void* self, void*, void* load) {
    const uint32_t r = AttachGeoms_orig(self, load);
    RepairAfterLoad();
    return r;
}

// ---- code that goes by weapon name ----
struct BorrowName {                                                        // the template carries the SPAS name while this object lives
    void* t; uint32_t old = 0;
    explicit BorrowName(void* templ) : t(IsOurs(templ) ? templ : nullptr) {
        if (t) { old = h2::rd<uint32_t>(t, 4); h2::wr(t, 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(kDonor))); }
    }
    ~BorrowName() { if (t) h2::wr(t, 4, old); }
};
using Fn1_t = uint32_t(__thiscall*)(void*, void*);
using Fn0_t = uint32_t(__thiscall*)(void*);
Fn1_t ReloadAnim_orig = nullptr, Recoil_orig = nullptr, MenuFind_orig = nullptr;
Fn0_t ReloadUpdate_orig = nullptr, AnimFor_orig = nullptr, ControlWeapon_orig = nullptr, ControlHands_orig = nullptr, ChamberUpdate_orig = nullptr;

uint32_t __fastcall ReloadAnim_hook(void* self, void*, void* templ) { BorrowName b(templ); return ReloadAnim_orig(self, templ); }
uint32_t __fastcall Recoil_hook(void* self, void*, void* item) { BorrowName b(IsOurWeapon(item) ? TemplateOf(item) : nullptr); return Recoil_orig(self, item); }
void* DonorIfOurs(void* name) { return name && _stricmp(static_cast<const char*>(name), kName) == 0 ? const_cast<char*>(kDonor) : name; }
uint32_t __fastcall AnimFor_hook(void* name, void*) { return AnimFor_orig(DonorIfOurs(name)); }                 // the name comes in ECX
uint32_t __fastcall MenuFind_hook(void* self, void*, void* name) { return MenuFind_orig(self, DonorIfOurs(name)); }

using Lookup_t = const char*(__stdcall*)(const char*, const void*);
Lookup_t Lookup_orig = nullptr;
const char* __stdcall Lookup_hook(const char* path, const void* data) {
    const char* at = path ? std::strstr(path, kName) : nullptr;
    if (!at) return Lookup_orig(path, data);
    char swapped[260];
    const size_t head = static_cast<size_t>(at - path), tail = std::strlen(at + sizeof kName - 1);
    if (head + sizeof kDonor + tail > sizeof swapped) return Lookup_orig(path, data);
    std::memcpy(swapped, path, head);
    std::memcpy(swapped + head, kDonor, sizeof kDonor - 1);
    std::memcpy(swapped + head + sizeof kDonor - 1, at + sizeof kName - 1, tail + 1);
    const char* r = Lookup_orig(swapped, data);
    if (!r) return r;
    if (std::strstr(path, "ShortNames/")) return kTextShort;
    if (std::strstr(path, "LongNames/"))  return kTextLong;
    const size_t n = std::strlen(path);
    if (n > 5 && std::strcmp(path + n - 5, "/Type") == 0) return kTextType;
    return r;
}

// ---- the pump ----
bool Paused() {
    void* menu = h2::rdp(Sys(), 0x170C);
    return menu && h2::rd<uint32_t>(menu, 0xF5);
}
void ShowPose(void* hands, void* anim, float atMs) {                       // the pose `atMs` milliseconds into the animation
    const int frames = anim ? h2::rd<int>(anim, 0x64) - h2::rd<int>(anim, 0x60) : 0;
    const int fps    = anim ? h2::rd<int>(anim, 0x6C) : 0;
    if (frames <= 0 || fps <= 0) return;
    float f = atMs * 0.001f * static_cast<float>(fps) / static_cast<float>(frames);
    f = f < 0.0f ? 0.0f : f > 1.0f ? 1.0f : f;
    const float blend = static_cast<float>(h2::rd<int>(anim, 0x5C)) / static_cast<float>(fps);
    h2::vcall<void>(hands, 0x230 / 4, anim, f, blend, 0, 1);               // SetBoneFrameBlend
    h2::vcall<void>(hands, 0x438 / 4, 0);                                  // SetAimInPosition(false)
}
void PlayTemplateSound(void* item, unsigned slot) {
    const uint32_t sound = h2::vcall<uint32_t>(TemplateOf(item), slot);
    if (sound) h2::vcall<void>(item, 0x2D8 / 4, sound);
}
// ZActionChamberItem: +0x08 hands (the hero), +0x0C ZIKHAND (slot 0x10 = its item), +0x2C start time (Execute sets it 0.3 s = 307 ticks ahead).
uint32_t __fastcall ChamberUpdate_hook(void* self, void*) {
    static void* action = nullptr; static int started = 0; static void* anim = nullptr; static bool sounded = false;
    void* item = h2::vcall<void*>(h2::rdp(self, 0x0C), 0x10 / 4);
    if (!IsOurWeapon(item)) return ChamberUpdate_orig(self);
    if (Paused()) return 1;                                                // as the original

    void* hands = h2::rdp(self, 0x08);
    const int start = h2::rd<int>(self, 0x2C);
    if (action != self || started != start) {
        action = self; started = start; sounded = false;
        anim = h2::vcall<void*>(hands, 0x338 / 4, static_cast<const char*>(g_cfg.anim));      // FindBestAnim
        static int logged = 0;
        if (logged < 5) {
            ++logged;
            h2::Log("pumpgun: pump, anim %s = %p, frames %d..%d at %d fps, sound %08X, rounds %d", g_cfg.anim, anim, anim ? h2::rd<int>(anim, 0x60) : 0,
                    anim ? h2::rd<int>(anim, 0x64) : 0, anim ? h2::rd<int>(anim, 0x6C) : 0, h2::vcall<uint32_t>(TemplateOf(item), 0x364 / 4), h2::vcall<int>(item, 0x338 / 4));
        }
    }
    const float ms = static_cast<float>(Now() - (start - 307)) * (1000.0f / 1024.0f) - static_cast<float>(g_cfg.delayMs);
    if (ms < 0.0f) return 1;
    const float t = ms / static_cast<float>(g_cfg.pumpMs);
    if (t >= 1.0f) { h2::callThis<void>(0x00485ED0, self, item); action = nullptr; return 0; }                 // ChamberWeapon: the round is in
    h2::vcall<void>(item, 0x2AC / 4, 6, 0);                                // SetState(chamber)
    if (!sounded && t * 100.0f >= static_cast<float>(g_cfg.soundAtPct)) {
        sounded = true;
        PlayTemplateSound(item, 0x364 / 4);                                // Chamber
    }
    ShowPose(hands, anim, static_cast<float>(g_cfg.fromMs) + t * static_cast<float>(g_cfg.toMs - g_cfg.fromMs));
    return 1;
}

// ---- the reload, shell by shell ----
void LoadOneShell(void* hero, void* item) {
    const int rounds = h2::vcall<int>(item, 0x338 / 4), reserve = h2::vcall<int>(hero, 0x528 / 4, item);       // GetAmmoFor
    if (rounds >= h2::vcall<int>(item, 0x340 / 4) || reserve <= 0) return;
    h2::vcall<void>(item, 0x33C / 4, rounds + 1);
    if (!h2::rd<uint8_t>(Db(), 0xB98)) h2::vcall<void>(hero, 0x52C / 4, item, reserve - 1);                    // SetAmmoFor; not with infinite ammo
    h2::wr<uint8_t>(hero, 0x1181, 1);                                      // the hero recounts his ammo in the next frame, as after picking some up
}
// ZHitmanActionReloadItem: +0x08 hands (the hero), +0x0C ZIKHAND, +0x28 start time (Execute sets it 0.3 s ahead).
uint32_t __fastcall ReloadUpdate_hook(void* self, void*) {
    static void* action = nullptr; static int started = 0, begin = 0, shells = 0, loaded = 0; static void* anim = nullptr; static bool sounded = false;
    void* item = h2::vcall<void*>(h2::rdp(self, 0x0C), 0x10 / 4);
    if (!g_cfg.shells || !IsOurWeapon(item)) return ReloadUpdate_orig(self);
    if (Paused()) return 1;

    void* hero = h2::rdp(self, 0x08);
    const int start = h2::rd<int>(self, 0x28), now = Now();
    if (action != self || started != start) {
        action = self; started = start; loaded = 0; sounded = false;
        begin = now > start ? now : start;                                 // later than the start time only when a save was made during the reload
        const int room = h2::vcall<int>(item, 0x340 / 4) - h2::vcall<int>(item, 0x338 / 4), reserve = h2::vcall<int>(hero, 0x528 / 4, item);
        shells = room < reserve ? room : reserve;
        if (shells < 0) shells = 0;
        anim = h2::vcall<void*>(hero, 0x338 / 4, static_cast<const char*>(g_cfg.anim));
        h2::Log("pumpgun: reload, %d shells (room %d, reserve %d)", shells, room, reserve);
    }
    if (now < begin) return 1;
    h2::vcall<void>(item, 0x2AC / 4, 5, 0);                                // SetState(reload)
    const float ms = static_cast<float>(now - begin) * (1000.0f / 1024.0f);
    const float push = static_cast<float>(g_cfg.shellMs), cycle = push + static_cast<float>(g_cfg.shellReturnMs);
    while (loaded < shells && ms >= static_cast<float>(loaded) * cycle + push * static_cast<float>(g_cfg.shellSoundAtPct) * 0.01f) {
        ++loaded;
        LoadOneShell(hero, item);
        PlayTemplateSound(item, 0x378 / 4);                                // Load
    }
    const float from = static_cast<float>(g_cfg.shellFromMs), to = static_cast<float>(g_cfg.shellToMs);
    const float shellsEnd = shells ? static_cast<float>(shells) * cycle - static_cast<float>(g_cfg.shellReturnMs) : 0.0f;                // no way back after the last one
    if (ms < shellsEnd) {
        const float in = ms - cycle * static_cast<float>(static_cast<int>(ms / cycle));
        ShowPose(hero, anim, in < push ? from + (to - from) * in / push : to - (to - from) * (in - push) / static_cast<float>(g_cfg.shellReturnMs));
        return 1;
    }
    const float t = (ms - shellsEnd) / static_cast<float>(g_cfg.pumpMs);
    if (t >= 1.0f) { h2::callThis<void>(0x004859B0, self, item); action = nullptr; return 0; }                 // ReloadWeapon: chambers and reports ReloadDone
    if (!sounded && t * 100.0f >= static_cast<float>(g_cfg.soundAtPct)) { sounded = true; PlayTemplateSound(item, 0x364 / 4); }
    ShowPose(hero, anim, to + t * (static_cast<float>(g_cfg.toMs) - to));
    return 1;
}

uint32_t __fastcall ControlWeapon_hook(void* hero, void*) {
    const uint32_t r = ControlWeapon_orig(hero);
    void* item = h2::vcall<void*>(hero, 0x4D4 / 4);                        // the item in the right hand
    if (!IsOurWeapon(item)) return r;
    if (h2::rd<int>(hero, 0x1182) > 0 || h2::rd<uint8_t>(Db(), 0xB98)) return r;              // reserve or infinite ammo: the original has done it
    if (h2::vcall<int>(item, 0x338 / 4) <= 0 || h2::vcall<bool>(item, 0x330 / 4)) return r;   // empty, or a round is chambered
    if (h2::vcall<bool>(hero, 0x3BC / 4, -1)) return r;                    // the hands are busy
    h2::callThis<void>(0x0051D6D0, hero, item);                            // rounds left: starts the chamber action
    return r;
}

// ---- getting the weapon ----
void Give(void* hero) {
    __try {
        uint32_t ref = h2::callThis<uint32_t>(0x0051A4A0, hero, static_cast<const char*>(kName), 1);           // IsItemInInventory(template name)
        void* held = h2::vcall<void*>(hero, 0x4D4 / 4);
        if (!ref && held) { h2::Log("pumpgun: empty your hands first (holster or drop what you hold)"); return; }
        // CLevelControl's item functions only use the geom that sends the message (+0x6E) and the hero's ref (+0x94).
        uint8_t level[0x100] = {};
        h2::wr(level, 0x6E, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(hero)));
        h2::wr(level, 0x94, PtrToRef(hero));
        if (ref) {
            h2::callThis<uint32_t>(0x00507F50, static_cast<void*>(level), RefToPtr(ref));     // AddAmmoFor
            h2::Log("pumpgun: already carried, ammo added");
            return;
        }
        ref = h2::callThis<uint32_t>(0x00507D20, static_cast<void*>(level), 0u, static_cast<const char*>(kName));                    // AddItem, with ammo
        ref = h2::callThis<uint32_t>(0x0051A4A0, hero, static_cast<const char*>(kName), 1);
        void* item = RefToPtr(ref);
        if (!item) { h2::Log("pumpgun: could not be added to the inventory"); return; }
        h2::vcall<void>(item, 0x33C / 4, h2::vcall<int>(item, 0x340 / 4));                    // full magazine
        h2::vcall<void>(hero, 0x4AC / 4, item, 1);                         // UseItem, as the inventory menu does
        h2::Log("pumpgun: given, item %p, rounds %d", item, h2::vcall<int>(item, 0x338 / 4));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        h2::Log("pumpgun: exception %08X while giving the weapon", GetExceptionCode());
    }
}
bool GameHasFocus() {
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    return pid == GetCurrentProcessId();
}
bool HandsFree(void* hero) {                                               // the conditions under which ControlHands itself does nothing
    return !Paused() && !h2::rd<uint8_t>(hero, 0x70) && !h2::rd<uint8_t>(hero, 0x1166) && !(h2::rd<uint32_t>(hero, 0xB61) & 0x400);
}
uint32_t __fastcall ControlHands_hook(void* hero, void*) {                 // once per frame, on the game's thread
    static bool wasDown = false;
    static void* lastHero = nullptr;
    static int   heroSince = 0;
    if (g_watch.Changed()) LoadConfig();
    const bool down = g_cfg.giveKey && (GetAsyncKeyState(g_cfg.giveKey) & 0x8000) && GameHasFocus();
    bool give = down && !wasDown;
    wasDown = down;
    const bool free = HandsFree(hero);
    if (g_cfg.giveAtStart && free) {                                               // one second after a new hero object appears
        const int now = Now();
        if (hero != lastHero || now < heroSince) { lastHero = hero; heroSince = now; }
        else if (heroSince >= 0 && now - heroSince > 1024) {
            heroSince = 0x7FFFFFFF;                                        // done for this hero
            if (!h2::callThis<uint32_t>(0x0051A4A0, hero, static_cast<const char*>(kName), 1)) give = true;
        }
    }
    if (give && free) Give(hero);
    return ControlHands_orig(hero);
}

const uint8_t kB_FindGeom[]      = {0x53, 0x55, 0x56, 0x8B, 0xD9, 0x8B, 0x03, 0x57};
const uint8_t kB_GeomLoad[]      = {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00, 0x6A, 0xFF};
const uint8_t kB_AttachGeoms[]   = {0x6A, 0xFF, 0x68, 0xC8, 0xBD, 0x62, 0x00, 0x64};
const uint8_t kB_Lookup[]        = {0x83, 0xEC, 0x0C, 0x53, 0x55, 0x56, 0x57, 0x8B};
const uint8_t kB_ChamberUpdate[] = {0xA1, 0x64, 0x8C, 0x6A, 0x00, 0x83, 0xEC, 0x08};
const uint8_t kB_ReloadUpdate[]  = {0x53, 0x56, 0x8B, 0xF1, 0x8A, 0x46, 0x5C, 0xB3};
const uint8_t kB_ControlWeapon[] = {0x83, 0xEC, 0x10, 0x53, 0x55, 0x56, 0x8B, 0xF1};
const uint8_t kB_ControlHands[]  = {0x55, 0x56, 0x8B, 0xF1, 0x8B, 0x06, 0x57, 0xFF};
const uint8_t kB_ReloadAnim[]    = {0x8B, 0x44, 0x24, 0x04, 0x8B, 0x40, 0x04, 0x85};
const uint8_t kB_AnimFor[]       = {0x51, 0x89, 0x4C, 0x24, 0x00, 0xE8, 0xF6, 0xFD};
const uint8_t kB_Recoil[]        = {0x53, 0x55, 0x56, 0x8B, 0x74, 0x24, 0x10, 0x8B};
const uint8_t kB_MenuFind[]      = {0x83, 0xEC, 0x0C, 0x53, 0x55, 0x8D, 0xA9, 0xEF};

template <class D, class O, size_t N> void Add(uintptr_t a, D* detour, O* orig, const char* name, const uint8_t (&bytes)[N]) {
    h2::HookRegistrar(a, reinterpret_cast<void*>(detour), reinterpret_cast<void**>(orig), name, bytes, N);
}
// Registered only when enabled: with the mod off, these addresses stay with their [decomp] reimplementations.
struct Reg {
    Reg() {
        if (GetPrivateProfileIntA("pumpgun", "Enable", 0, kIni) != 1) return;
        LoadConfig();
        Add(0x004410E0, &FindGeom_hook, &FindGeom_orig, "pumpgun_FindGeom", kB_FindGeom);
        Add(0x00426D30, &GeomLoad_hook, &GeomLoad_orig, "pumpgun_GeomBufferLoad", kB_GeomLoad);
        Add(0x00427580, &AttachGeoms_hook, &AttachGeoms_orig, "pumpgun_AttachGeoms", kB_AttachGeoms);
        Add(0x0042A870, &Lookup_hook, &Lookup_orig, "pumpgun_TextLookup", kB_Lookup);
        Add(0x00485FA0, &ChamberUpdate_hook, &ChamberUpdate_orig, "pumpgun_ChamberUpdate", kB_ChamberUpdate);
        Add(0x00525550, &ReloadUpdate_hook, &ReloadUpdate_orig, "pumpgun_ReloadUpdate", kB_ReloadUpdate);
        Add(0x0051C7A0, &ControlWeapon_hook, &ControlWeapon_orig, "pumpgun_ControlWeapon", kB_ControlWeapon);
        Add(0x0051C470, &ControlHands_hook, &ControlHands_orig, "pumpgun_ControlHands", kB_ControlHands);
        Add(0x005258C0, &ReloadAnim_hook, &ReloadAnim_orig, "pumpgun_GetReloadAnim", kB_ReloadAnim);
        Add(0x00525890, &AnimFor_hook, &AnimFor_orig, "pumpgun_GetAnimFor", kB_AnimFor);
        Add(0x0051E7E0, &Recoil_hook, &Recoil_orig, "pumpgun_UpdateRecoilInfo", kB_Recoil);
        Add(0x0054A280, &MenuFind_hook, &MenuFind_orig, "pumpgun_MenuFindWeapon", kB_MenuFind);
    }
} g_reg;

} // namespace
