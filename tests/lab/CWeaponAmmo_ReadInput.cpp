// Differential test: CWeaponAmmo_ReadInput (0x005606D0, __thiscall, 1 stack arg, RET 4) against the original. g_pSysInterface = the SysIf fixture. Mocked: 0x005C1430 (RET 0,
// logs the stream, random EAX), 0x00424330 / 0x00424310 (RET 4, log engine and value, random EAX), 0x00422270 (returns the scene block), scene slot 24 (RET 12, naked
// pass-through: logs its 3 args and the entry EAX, returns entry EAX / AL only / full: that is the function's EAX). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/CWeaponAmmo_ReadInput.cpp"

namespace {
alignas(16) uint8_t T5606D0_scene[0x40];
lab::MockVT T5606D0_svt;

uint32_t __fastcall T5606D0_M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return (uint32_t)(uintptr_t)T5606D0_scene;
}
uint32_t __cdecl T5606D0_H24(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(24, ecxv, a, b, c, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T5606D0_M24() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call T5606D0_H24
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x005606D0, 373, CWeaponAmmo_ReadInput) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005606D0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00422270, (void*)&T5606D0_M422270);
    cm.sites({0x005606DB, 0x005606EC, 0x005606F9, 0x0056070B, 0x00560718, 0x0056072A, 0x00560737, 0x00560748, 0x00560755, 0x00560767, 0x00560774,
              0x00560786, 0x00560793, 0x00560814, 0x0056082F});
    if (!cm.ok()) c.fail("call mock setup failed");
    T5606D0_svt.set(24, (void*)&T5606D0_M24);
    alignas(16) uint8_t self[0x190];
    alignas(16) uint8_t in[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(in, sizeof in);
    sc.add(T5606D0_scene, sizeof T5606D0_scene);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, in, sizeof in);
        lab::fill(c.rng, T5606D0_scene, sizeof T5606D0_scene);
        lab::putp(T5606D0_scene, 0, T5606D0_svt.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, in); }, [&] { return h2::impl::CWeaponAmmo_ReadInput(self, nullptr, in); });
    }
}
