// Global game speed: replaces the Cheat Engine pointer workaround for the console variable ip_timemultiplier.
//
// Read from the exe (see docs/ENGINE_NOTES.md):
//   float at [g_pSysInterface + 0x193C]       g_pSysInterface = *(void**)0x006A8C64
//   0x00413A5E   initialised to 1.0f by the system interface
//   0x00419374   the frame update multiplies the clamped frame time by it before adding it to the game clock (so it is the speed)
//   0x0051F011   ZHITMAN2_vf338 sets it to 0.5 (a built-in hero slow motion) and 0x0051F238 / 0x00506395 reset it to 1.0
//
// h2re.ini, section [game] (hot-reloaded):   TimeScale = 1.0      1.0 (or 0) = leave the game alone
//                                                                  0.5 = half speed, 2.0 = double speed, ...
// A small worker thread applies it. It only takes over when the field holds 1.0 (the game's "normal") or our own last value, so the
// game's own slow motion (0.5 set by the hero code) is never overwritten, and when the game resets the field to 1.0 we re-apply.
#include <windows.h>
#include <cstdlib>
#include "h2/hook.h"
#include "h2/ini.h"

namespace {

constexpr uintptr_t kSysInterfacePtr = 0x006A8C64;
constexpr uintptr_t kTimeMulOffset   = 0x193C;

float ReadScaleFromIni() {
    char buf[32] = {};
    GetPrivateProfileStringA("game", "TimeScale", "1.0", buf, sizeof buf, ".\\h2re.ini");
    float v = static_cast<float>(atof(buf));
    if (v <= 0.0f) return 1.0f;            // 0 / garbage = off
    if (v > 20.0f) v = 20.0f;              // keep the simulation sane
    return v;
}

// Returns a pointer to the game's time multiplier, or null while the system interface does not exist yet.
float* TimeMultiplierField() {
    __try {
        uint8_t* sys = *reinterpret_cast<uint8_t**>(kSysInterfacePtr);
        if (!sys) return nullptr;
        return reinterpret_cast<float*>(sys + kTimeMulOffset);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

DWORD WINAPI Worker(LPVOID) {
    h2::IniWatch watch;
    float desired = 1.0f;
    float applied = 1.0f;          // the value we last wrote (the engine's default 1.0 at start)
    long  logged  = 0;
    for (;;) {
        if (watch.Changed()) {
            desired = ReadScaleFromIni();
            h2::Log("TimeScale: %g", desired);
        }
        if (float* f = TimeMultiplierField()) {
            __try {
                const float cur = *f;
                if (cur == applied) {
                    if (desired != applied) { *f = desired; applied = desired; if (logged++ < 40) h2::Log("TimeScale: field set to %g", desired); }
                } else if (cur == 1.0f && desired != 1.0f) {
                    *f = desired; applied = desired;                       // the game reset it to normal: re-apply
                    if (logged++ < 40) h2::Log("TimeScale: re-applied %g (game had reset it)", desired);
                }                                                          // anything else is the game's own slow motion: leave it
            } __except (EXCEPTION_EXECUTE_HANDLER) {}
        }
        Sleep(20);
    }
    return 0;   // not reached; the worker lives as long as the process
}

void Start() { CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr); }

struct Registrar { Registrar() { h2::AtStartup(&Start); } } g_registrar;

} // namespace
