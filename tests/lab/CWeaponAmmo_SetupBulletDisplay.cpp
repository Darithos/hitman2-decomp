// Differential test: CWeaponAmmo_SetupBulletDisplay (0x00560A20) against the original code. __thiscall, no stack argument, plain RET.
// self (+0x76 -> W, +0x16E -> OSD, +0xFE -> T), W (vf203 -> A, vf192 -> B, vf208 = n, vf206 = m, vf207 1 arg; [W+4] = name pointer or 0), A / B (vf196 = 7 / 8 / 9 /
// random), sys (vf064 -> F; F's slot 66 is a __cdecl variadic mock with 4 logged args), T (vf149, vf139 1 arg; vf143 1 arg NAKED pass-through: returns its entry
// EAX unchanged / AL replaced / random, so the vtable preload is checked). Direct: 0x00563540 (RET 4, always writes EAX: MockU32), 0x00619070 (__cdecl strcasecmp:
// 0 or not), 0x00560C30 (RET 4), 0x00563400 (RET 0xC). n / m driven around the compare boundaries (equal, negative m, 15 / 16).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/CWeaponAmmo_SetupBulletDisplay.cpp"

namespace {
alignas(16) uint8_t wa_self[0x180];
alignas(16) uint8_t wa_W[0x20];
alignas(16) uint8_t wa_A[0x10];
alignas(16) uint8_t wa_B[0x10];
alignas(16) uint8_t wa_F[0x10];
alignas(16) uint8_t wa_T[0x10];
alignas(16) uint8_t wa_OSD[0x10];
int32_t wa_n = 0, wa_m = 0;

void* __fastcall wa_vf203(void* s, void*) { lab::rec(0xA0000203, s); return wa_A; }
void* __fastcall wa_vf192(void* s, void*) { lab::rec(0xA0000192, s); return wa_B; }
uint32_t __fastcall wa_vf196(void* s, void*) { lab::rec(0xA0000196, s); const uint32_t r = lab::ret32(); return (r % 4 == 3) ? lab::ret32() : 7 + r % 4; }
uint32_t __fastcall wa_vf208(void* s, void*) { lab::rec(0xA0000208, s); return (uint32_t)wa_n; }
uint32_t __fastcall wa_vf206(void* s, void*) { lab::rec(0xA0000206, s); return (uint32_t)wa_m; }
void* __fastcall wa_vf064(void* s, void*) { lab::rec(0xA0000064, s); return wa_F; }
uint32_t __cdecl wa_fmt(void* f, void* buf, uint32_t fmt, uint32_t v) { lab::rec(0xA0000066, nullptr, (uint32_t)(uintptr_t)f, (uint32_t)(uintptr_t)buf, fmt, v); return lab::ret32(); }
uint32_t __cdecl wa_strcmp(uint32_t a, uint32_t b) { lab::rec(0x00619070, nullptr, a, b); return (lab::ret32() & 1) ? 0u : lab::ret32() | 1u; }
uint32_t __cdecl wa_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(0xA0000143, ecxIn, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void wa_vf143() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call wa_H
                                            add  esp, 12
                                            ret  4 } }
} // namespace

LAB_TEST(0x00560A20, 370, CWeaponAmmo_SetupBulletDisplay) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x00560A20;
    lab::CallMocks cm;
    cm.mock(0x00563540, (void*)&lab::MockU32<0x00563540, uint32_t>::fn);
    cm.mock(0x00619070, (void*)&wa_strcmp);
    cm.mock(0x00560C30, (void*)&lab::MockU32<0x00560C30, uint32_t>::fn);
    cm.mock(0x00563400, (void*)&lab::MockU32<0x00563400, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00560A5E, 0x00560A9B, 0x00560ACB, 0x00560B1D, 0x00560B41});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vw, va, vf, vt;
    vw.set(203, (void*)&wa_vf203);
    vw.set(192, (void*)&wa_vf192);
    vw.set(208, (void*)&wa_vf208);
    vw.set(206, (void*)&wa_vf206);
    vw.set(207, (void*)&lab::MockU32<0xA0000207, uint32_t>::fn);
    va.set(196, (void*)&wa_vf196);
    vf.set(66, (void*)&wa_fmt);
    vt.set(149, (void*)&lab::MockU32<0xA0000149, uint32_t>::fn);
    vt.set(139, (void*)&lab::MockU32<0xA0000139, uint32_t>::fn);
    vt.set(143, (void*)&wa_vf143);

    lab::SysIf sys;
    sys.vt.set(64, (void*)&wa_vf064);
    lab::Scene sc;
    sc.add(wa_self, sizeof wa_self);
    sc.add(wa_W, sizeof wa_W);
    sc.add(wa_A, sizeof wa_A);
    sc.add(wa_B, sizeof wa_B);
    sc.add(wa_F, sizeof wa_F);
    sc.add(wa_T, sizeof wa_T);
    sc.add(wa_OSD, sizeof wa_OSD);
    sys.declare(sc);
    static const int32_t vals[] = {-5, -1, 0, 1, 14, 15, 16, 17, 30, 100};

    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, wa_self, sizeof wa_self);
        lab::fill(c.rng, wa_W, sizeof wa_W);
        lab::fill(c.rng, wa_A, sizeof wa_A);
        lab::fill(c.rng, wa_B, sizeof wa_B);
        lab::fill(c.rng, wa_F, sizeof wa_F);
        lab::fill(c.rng, wa_T, sizeof wa_T);
        lab::fill(c.rng, wa_OSD, sizeof wa_OSD);
        sys.fill(c.rng);
        lab::putp(wa_self, 0x76, wa_W);
        lab::putp(wa_self, 0x16E, wa_OSD);
        lab::putp(wa_self, 0xFE, wa_T);
        lab::putp(wa_W, 0, vw.slot);
        lab::putp(wa_A, 0, va.slot);
        lab::putp(wa_B, 0, va.slot);
        lab::putp(wa_F, 0, vf.slot);
        lab::putp(wa_T, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(wa_W, 4, 0);
        wa_n = vals[c.rng.below(10)];
        wa_m = (c.rng.below(3) == 0) ? wa_n : vals[c.rng.below(10)];
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(wa_self); },
                  [&] { return h2::impl::CWeaponAmmo_SetupBulletDisplay(wa_self, nullptr); });
    }
}
