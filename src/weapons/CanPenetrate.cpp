// CPenetrateEvent message handler -- 0x004D6FF0 (hitman2\background\penetrate.cpp)
//
//   int __thiscall HandleMsg(CPenetrateEvent* this, uint16_t msgId, void* data);      // RET 8, always returns 0
//
// Original, from the disassembly (see docs/HIT_MODEL.md):
//   if (msgId == *(uint16_t*)0x006AE8F0)                      // the "CanPenetrate" message id
//       W        = *(void**)data                              // the weapon item that fired
//       ammoType = W->vf203()->vf200(0)->vf196()              // item -> weapon template -> ammo template -> Type
//       if (this->mask(+0x72) & (1 << ammoType)) ((uint8_t*)data)[4] = 1;      // the shot may pass through
//   return 0;
//
// The handler is called for EVERY message sent to the obstacle's event object, not only CanPenetrate.
//
// Modding / diagnosis switches (h2re.ini, section [weapons]; defaults reproduce the original exactly):
//   Penetration = 0   0 = original; 1 = every shot may pass through every obstacle that answers CanPenetrate;
//                     2 = nothing passes through such an obstacle
//   LogPenetrate = 0  1 = log the first 400 CanPenetrate queries (obstacle, its mask, the ammo Type, the answer)
#include <windows.h>
#include <cstdint>
#include "h2/hook.h"
#include "h2/ini.h"

namespace {

constexpr uintptr_t kCanPenetrateId = 0x006AE8F0;      // uint16_t, registered by 0x4D6FA0

using Fn0   = void*(__thiscall*)(void*);
using Fn1   = void*(__thiscall*)(void*, int);
using FnInt = int  (__thiscall*)(void*);

int (__thiscall* HandleMsg_orig)(void*, uint32_t, void*) = nullptr;

struct Config { int mode = 0; int log = 0; bool loaded = false; } g_cfg;
h2::IniWatch g_watch;

void LoadConfig() {
    g_cfg.mode   = GetPrivateProfileIntA("weapons", "Penetration", 0, ".\\h2re.ini");
    g_cfg.log    = GetPrivateProfileIntA("weapons", "LogPenetrate", 0, ".\\h2re.ini");
    g_cfg.loaded = true;
    h2::Log("CanPenetrate: Penetration=%d LogPenetrate=%d", g_cfg.mode, g_cfg.log);
}

void** VT(void* o) { return *reinterpret_cast<void***>(o); }

int __fastcall HandleMsg_hook(uint8_t* self, void* /*edx*/, uint32_t msgIdDword, uint8_t* data) {
    if (g_watch.Changed()) LoadConfig();          // h2re.ini is re-read while the game runs
    const uint16_t msgId = static_cast<uint16_t>(msgIdDword);
    if (msgId != *reinterpret_cast<uint16_t*>(kCanPenetrateId)) return 0;

    void* weapon = *reinterpret_cast<void**>(data);
    void* tpl    = reinterpret_cast<Fn0>(VT(weapon)[203])(weapon);
    void* ammo   = reinterpret_cast<Fn1>(VT(tpl)[200])(tpl, 0);
    const int ammoType = reinterpret_cast<FnInt>(VT(ammo)[196])(ammo);
    const uint32_t mask = *reinterpret_cast<uint32_t*>(self + 0x72);
    const bool original = ((1u << (ammoType & 31)) & mask) != 0;

    bool answer = original;
    if (g_cfg.mode == 1) answer = true;
    if (g_cfg.mode == 2) answer = false;
    if (answer) data[4] = 1;

    if (g_cfg.log) {
        static long n = 0;
        if (n < 400) {
            ++n;
            h2::Log("CanPenetrate query %ld: obstacle=%p mask=%08X ammoType=%d original=%s answer=%s",
                    n, self, mask, ammoType, original ? "yes" : "no", answer ? "yes" : "no");
        }
    }
    return 0;
}

const uint8_t kBytes[] = {0x66, 0x8B, 0x44, 0x24, 0x04, 0x66, 0x3B, 0x05, 0xF0, 0xE8, 0x6A, 0x00, 0x56, 0x57, 0x8B, 0xF9};

} // namespace

H2_REGISTER_HOOK_CHECKED(0x004D6FF0, CPenetrateEvent_HandleMsg, HandleMsg_hook, &HandleMsg_orig, kBytes);
