// ZHITMAN2 ApplyDamage -- 0x0051AD90 (Ghidra: FUN_0051ad90; named ZHITMAN2_ApplyDamage)
//
//   void __thiscall ApplyDamage(ZHITMAN2* this, float amount);        // RET 4
//
// Read from the disassembly (docs/HERO_MODEL.md): unless the console variable God is set it does hp(+0xD72) -= amount, sends the HUD
// message MSG_SETHITPOINTS (percent = 100 * hp / max(+0xD76)), then calls the death routine (vtable slot 338) when hp <= 0, otherwise
// plays the pain reaction. Called from the hero's bullet-hit handler (amount = zone multiplier * int(weapon damage)) and from at
// least two other sources, so scaling `amount` here scales ALL damage the hero takes.
//
// This hook wraps the original: it multiplies `amount` and lets the original do everything else.
//
// h2re.ini, section [player] (hot-reloaded):
//   DamageTaken   = 1.0   multiplier on every hit point the hero loses (0 = unhurtable without God, 2 = double damage)
//   LogHeroDamage = 0     1 = log the first 200 damage events (amount, multiplier, hp before/after, max hp)
#include <windows.h>
#include <cstdlib>
#include "h2/hero.h"
#include "h2/hook.h"
#include "h2/ini.h"

namespace h2 { std::atomic<void*> g_hero{nullptr}; }

namespace {

void (__thiscall* ApplyDamage_orig)(void*, float) = nullptr;

struct Config { float scale = 1.0f; int log = 0; } g_cfg;
h2::IniWatch g_watch;

void LoadConfig() {
    char buf[32] = {};
    GetPrivateProfileStringA("player", "DamageTaken", "1.0", buf, sizeof buf, ".\\h2re.ini");
    g_cfg.scale = static_cast<float>(atof(buf));
    if (g_cfg.scale < 0.0f) g_cfg.scale = 0.0f;
    g_cfg.log = GetPrivateProfileIntA("player", "LogHeroDamage", 0, ".\\h2re.ini");
    h2::Log("HeroDamage: DamageTaken=%g LogHeroDamage=%d", g_cfg.scale, g_cfg.log);
}

void __fastcall ApplyDamage_hook(uint8_t* self, void* /*edx*/, float amount) {
    if (g_watch.Changed()) LoadConfig();
    h2::g_hero.store(self);
    const float hpBefore = *reinterpret_cast<float*>(self + h2::kHeroHpOff);
    ApplyDamage_orig(self, amount * g_cfg.scale);
    if (g_cfg.log) {
        static long n = 0;
        if (n < 200) {
            ++n;
            h2::Log("hero damage %ld: amount=%g x%g -> %g, hp %g -> %g (max %g)", n, amount, g_cfg.scale, amount * g_cfg.scale,
                    hpBefore, *reinterpret_cast<float*>(self + h2::kHeroHpOff), *reinterpret_cast<float*>(self + h2::kHeroMaxHpOff));
        }
    }
}

const uint8_t kBytes[] = {0xD9, 0x05, 0x14, 0xB6, 0x6A, 0x00, 0x56, 0xD8, 0x1D, 0xF0, 0xB7, 0x63, 0x00};

} // namespace

H2_REGISTER_HOOK_CHECKED(0x0051AD90, ZHITMAN2_ApplyDamage, ApplyDamage_hook, &ApplyDamage_orig, kBytes);
