// ZItemTemplateWeapon::ComputeDamageAtDistance -- 0x00475880 (vtable slot 207)
//
//   float __thiscall ComputeDamageAtDistance(ZItemTemplateWeapon* this, ZItemAmmo* ammoItem, float distanceCm);
//
// Original (see docs/WEAPON_MODEL.md and docs/HIT_MODEL.md):
//   tpl = ammoItem->vf192()                                  ; the ammo item's template
//   if (!tpl) return 0
//   near = this+0xCC, far = this+0xD0, mul = this+0xD4       ; cm, cm, DamageMul
//   d <= near : tpl->vf194() (NearDamage) * mul
//   d >  far  : tpl->vf195() (FarDamage)  * mul
//   else      : lerp(NearDamage, FarDamage, (d-near)/(far-near)) * mul
//
// Modding switches (h2re.ini, section [weapons]; defaults reproduce the original exactly):
//   DamageFalloff = 1   1 = original; 0 = no falloff (always the near damage, at any distance)
//   DamageScale   = 1.0 multiplies every weapon hit's damage
//   VerifyDamage  = 0   1 = also run the original for the first 200 calls and log any difference (differential test)
#include <windows.h>
#include <cmath>
#include <cstdlib>
#include "h2/hook.h"
#include "h2/ini.h"

namespace {

using GetTemplateFn = void* (__thiscall*)(void* ammoItem);   // vf192
using GetDamageFn   = float(__thiscall*)(void* ammoTemplate); // vf194 near, vf195 far
using OrigFn        = float(__thiscall*)(void* self, void* ammoItem, float distance);

OrigFn ComputeDamage_orig = nullptr;

struct Config {
    int    falloff = 1;
    float  scale   = 1.0f;
    int    verify  = 0;
    bool   loaded  = false;
} g_cfg;
h2::IniWatch g_watch;

void LoadConfig() {
    g_cfg.falloff = GetPrivateProfileIntA("weapons", "DamageFalloff", 1, ".\\h2re.ini");
    g_cfg.verify  = GetPrivateProfileIntA("weapons", "VerifyDamage", 0, ".\\h2re.ini");
    char buf[32] = {};
    GetPrivateProfileStringA("weapons", "DamageScale", "1.0", buf, sizeof buf, ".\\h2re.ini");
    g_cfg.scale  = static_cast<float>(atof(buf));
    g_cfg.loaded = true;
    h2::Log("ComputeDamageAtDistance: DamageFalloff=%d DamageScale=%g VerifyDamage=%d", g_cfg.falloff, g_cfg.scale, g_cfg.verify);
}

void** VTable(void* obj) { return *reinterpret_cast<void***>(obj); }

float Reimplemented(uint8_t* self, void* ammoItem, float d) {
    void* tpl = reinterpret_cast<GetTemplateFn>(VTable(ammoItem)[192])(ammoItem);
    if (!tpl) return 0.0f;
    const float nearR = *reinterpret_cast<float*>(self + 0xCC);
    const float farR  = *reinterpret_cast<float*>(self + 0xD0);
    const float mul   = *reinterpret_cast<float*>(self + 0xD4);
    auto nearDamage = reinterpret_cast<GetDamageFn>(VTable(tpl)[194]);
    auto farDamage  = reinterpret_cast<GetDamageFn>(VTable(tpl)[195]);
    if (g_cfg.falloff == 0) return nearDamage(tpl) * mul;
    if (d <= nearR) return nearDamage(tpl) * mul;
    if (farR < d)   return farDamage(tpl) * mul;
    const float n = nearDamage(tpl);
    const float f = farDamage(tpl);
    return (n - ((d - nearR) / (farR - nearR)) * (n - f)) * mul;
}

float __fastcall ComputeDamage_hook(uint8_t* self, void* /*edx*/, void* ammoItem, float d) {
    if (g_watch.Changed()) LoadConfig();          // h2re.ini is re-read while the game runs
    float r = Reimplemented(self, ammoItem, d);
    if (g_cfg.verify) {
        static long calls = 0, bad = 0;
        if (calls < 200) {
            ++calls;
            // The original ignores the falloff switch, so compare it against the unmodified model only.
            const int saved = g_cfg.falloff;
            g_cfg.falloff = 1;
            const float mine = Reimplemented(self, ammoItem, d);
            g_cfg.falloff = saved;
            const float orig = ComputeDamage_orig(self, ammoItem, d);
            const bool differs = std::fabs(mine - orig) > 1e-4f * (1.0f + std::fabs(orig));
            if (differs) {
                ++bad;
                h2::Log("VERIFY MISMATCH ComputeDamageAtDistance: d=%g mine=%g original=%g", d, mine, orig);
            } else if (calls <= 30) {
                h2::Log("verify ok: call %ld d=%g cm mine=%g original=%g (out=%g after switches)", calls, d, mine, orig, r * g_cfg.scale);
            }
            if (calls == 200) h2::Log("VERIFY ComputeDamageAtDistance: 200 calls compared, %ld mismatches", bad);
        }
    }
    return r * g_cfg.scale;
}

const uint8_t kBytes[] = {0x51, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x4C, 0x24, 0x10, 0x8B, 0x01, 0xFF, 0x90, 0x00, 0x03};

} // namespace

H2_REGISTER_HOOK_CHECKED(0x00475880, ComputeDamageAtDistance, ComputeDamage_hook, &ComputeDamage_orig, kBytes);
