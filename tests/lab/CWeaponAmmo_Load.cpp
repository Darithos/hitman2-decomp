// Differential test: CWeaponAmmo_Load (0x005614F0, __thiscall, 1 stack arg, RET 4) against the original. g_pSysInterface = the SysIf fixture (engine at +0x98 = the ECX of
// 0x00424330). Mocked: slot 9 of this (naked pass-through: entry EAX / AL only / full), 0x005606D0 (RET 4), 0x0042BDE0 / 0x0042BE20 / 0x0042BEA0 (RET 4: write 4 / 1 / 12
// scripted bytes through the pointer, log the stream and the pointer as an offset into `this` (or "stack" for the frame dword), random EAX), 0x00424330 (logs engine and ref,
// random EAX). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/CWeaponAmmo_Load.cpp"

namespace {
uint8_t* T5614F0_self = nullptr;
lab::MockVT T5614F0_vt;
uint32_t T5614F0_off(const void* p) {
    const uint8_t* b = (const uint8_t*)p;
    return (b >= T5614F0_self && b < T5614F0_self + 0x170) ? (uint32_t)(b - T5614F0_self) : 0xFFFFFFFFu;
}
void T5614F0_put(uint32_t id, void* self, uint8_t* p, int n) {
    lab::rec(id, self, T5614F0_off(p));
    for (int i = 0; i < n; ++i) p[i] = (uint8_t)lab::ret32();
}
uint32_t __fastcall T5614F0_MDE0(void* self, void*, uint8_t* p) { T5614F0_put(0x0042BDE0, self, p, 4); return lab::ret32(); }
uint32_t __fastcall T5614F0_ME20(void* self, void*, uint8_t* p) { T5614F0_put(0x0042BE20, self, p, 1); return lab::ret32(); }
uint32_t __fastcall T5614F0_MEA0(void* self, void*, uint8_t* p) { T5614F0_put(0x0042BEA0, self, p, 12); return lab::ret32(); }
uint32_t __cdecl T5614F0_H9(uint32_t eaxIn, void* ecxv) {
    lab::rec(9, ecxv, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T5614F0_M9() {
    __asm {
        push ecx
        push eax
        call T5614F0_H9
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005614F0, 370, CWeaponAmmo_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005614F0;
    lab::CallMocks cm;
    cm.mock(0x005606D0, (void*)&lab::MockU32<0x005606D0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&T5614F0_MDE0);
    cm.mock(0x0042BE20, (void*)&T5614F0_ME20);
    cm.mock(0x0042BEA0, (void*)&T5614F0_MEA0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00561501, 0x00561510, 0x0056151E, 0x0056152C, 0x0056153A, 0x00561548, 0x00561556, 0x00561564, 0x00561570, 0x00561586, 0x00561595,
              0x005615AB, 0x005615BD, 0x005615D3, 0x005615E5, 0x005615FB, 0x0056160F, 0x0056161D, 0x0056162B, 0x00561639, 0x00561647, 0x00561655});
    if (!cm.ok()) c.fail("call mock setup failed");
    T5614F0_vt.set(9, (void*)&T5614F0_M9);
    alignas(16) uint8_t self[0x170];
    alignas(16) uint8_t strm[0x20];
    T5614F0_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::putp(self, 0, T5614F0_vt.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::CWeaponAmmo_Load(self, nullptr, strm); });
    }
}
