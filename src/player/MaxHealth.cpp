// Hero max health: an absolute override of ZHITMAN2 +0xD76 (max hp); current hp (+0xD72) is rescaled by new/old so the HUD bar stays put.
//
// The game sets these fields several times per level (docs/HERO_MODEL.md): the constructor writes 60.0, ZHITMAN2_vf083 then sets max to
// 50 / 40 for difficulty 2 / 3 (hp = max), and the mission code (FUN_004FA440 and two siblings) doubles max for difficulty 1. The AllocEntity
// hook records the hero object (size 0x1263) in h2::g_hero; a worker thread re-applies the configured maximum whenever the game's value
// differs, so the override wins no matter in which order those writers run.
//
// h2re.ini, section [player] (hot-reloaded):   MaxHealth = 0     0 = off (game values); e.g. 300 = max and full health 300.
// Level scripts that write hp absolutely, or a loaded save, are not interfered with beyond the max field being re-asserted.
#include <windows.h>
#include <cstdlib>
#include "h2/hero.h"
#include "h2/hook.h"
#include "h2/ini.h"

namespace {

float ReadMaxFromIni() {
    char buf[32] = {};
    GetPrivateProfileStringA("player", "MaxHealth", "0", buf, sizeof buf, ".\\h2re.ini");
    const float v = static_cast<float>(atof(buf));
    if (v <= 0.0f) return 0.0f;
    return v > 100000.0f ? 100000.0f : v;
}

DWORD WINAPI Worker(LPVOID) {
    h2::IniWatch watch;
    float cfg = 0.0f;
    float applied = 0.0f;           // our last written max (0 = none yet)
    void* lastHero = nullptr;
    long logged = 0;
    for (;;) {
        if (watch.Changed()) { cfg = ReadMaxFromIni(); h2::Log("MaxHealth: %g", cfg); }
        uint8_t* hero = static_cast<uint8_t*>(h2::g_hero.load());
        if (hero != lastHero) { lastHero = hero; applied = 0.0f; }          // a new hero object (new level)
        if (hero && cfg > 0.0f) {
            __try {
                float* hp = reinterpret_cast<float*>(hero + h2::kHeroHpOff);
                float* mx = reinterpret_cast<float*>(hero + h2::kHeroMaxHpOff);
                const float old = *mx;
                // sanity bounds guard against a stale/garbage object: only act on plausible values
                if (old != cfg && old >= 1.0f && old <= 100000.0f && *hp > -100000.0f && *hp < 100000.0f) {
                    *hp = *hp * (cfg / old);
                    *mx = cfg;
                    applied = cfg;
                    if (logged++ < 60) h2::Log("MaxHealth: max %g -> %g, hp now %g", old, cfg, *hp);
                }
            } __except (EXCEPTION_EXECUTE_HANDLER) {}
        }
        Sleep(50);
    }
    return 0;
}

void Start() { CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr); }

struct Registrar { Registrar() { h2::AtStartup(&Start); } } g_registrar;

} // namespace
