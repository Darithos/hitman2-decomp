// Differential test: ZItemWeapon_vf171 (0x00477F50), a weapon state switch. Mock objects: this (vtable with slots 48/11/12/195.. mocked), the object at this+8 (flag word at +0x3C: bit 10 random),
// the objects the entity lookup 0x00424330 returns (or null; mock logs ECX = [g_pSysInterface+0x98] and the id) and the object slot 203 returns (slot 195 mocked). 0x004746C0 (default / unknown
// state path, RET 8) is mocked. Global 0x006A8C88 holds a logging handler (never null: the null-handler INT3 path runs on into the next function in the original and cannot be driven; that one
// instruction stays uncovered). newState is drawn from 0..8 (plus an equal-to-current case). EAX is compared in full; the mocks of the virtual slots whose result reaches EAX return random values.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemWeapon_vf171.cpp"

namespace {
alignas(16) uint8_t g_oq[2][0x40];
alignas(16) uint8_t g_oo[0x40];
uint32_t __cdecl HMock() { lab::rec(0x006A8C88, nullptr); return 0; }
uint32_t __fastcall Mock424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (uint32_t)(uintptr_t)g_oq[(r >> 1) & 1] : 0u;
}
uint32_t __fastcall M203(void* self, void*) {
    lab::rec(203, self);
    (void)lab::ret32();
    return (uint32_t)(uintptr_t)g_oo;
}
} // namespace

LAB_TEST(0x00477F50, 494, ZItemWeapon_vf171) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00477F50;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&Mock424330);
    cm.mock(0x004746C0, (void*)&lab::MockU32<0x004746C0, uint32_t, uint32_t>::fn);
    cm.sites({0x00477FDE, 0x00478001, 0x00478132});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x100], p8[0x60];
    lab::MockVT vSelf, vQ, vO;
    vSelf.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vSelf.set(209, (void*)&lab::MockBool<209>::fn);
    vSelf.set(217, (void*)&lab::MockU32<217>::fn);
    vSelf.set(213, (void*)&lab::MockU32<213>::fn);
    vSelf.set(215, (void*)&lab::MockU32<215>::fn);
    vSelf.set(212, (void*)&lab::MockU32<212, uint32_t>::fn);
    vSelf.set(218, (void*)&lab::MockU32<218>::fn);
    vSelf.set(214, (void*)&lab::MockU32<214>::fn);
    vSelf.set(216, (void*)&lab::MockU32<216>::fn);
    vSelf.set(12, (void*)&lab::MockU32<12>::fn);
    vSelf.set(11, (void*)&lab::MockU32<11>::fn);
    vSelf.set(203, (void*)&M203);
    vQ.set(11, (void*)&lab::MockU32<11>::fn);
    vO.set(195, (void*)&lab::MockBool<195>::fn);

    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p8, sizeof p8);
    sc.add(g_oq[0], sizeof g_oq[0]);
    sc.add(g_oq[1], sizeof g_oq[1]);
    sc.add(g_oo, sizeof g_oo);
    sys.declare(sc);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p8, sizeof p8);
        lab::fill(c.rng, g_oq[0], sizeof g_oq[0]);
        lab::fill(c.rng, g_oq[1], sizeof g_oq[1]);
        lab::fill(c.rng, g_oo, sizeof g_oo);
        sys.fill(c.rng);
        lab::putp(self, 0, vSelf.slot);
        lab::putp(g_oq[0], 0, vQ.slot);
        lab::putp(g_oq[1], 0, vQ.slot);
        lab::putp(g_oo, 0, vO.slot);
        lab::putp(self, 8, p8);
        const uint32_t sel = c.rng.u32();
        const uint32_t ns = (sel & 0xF) < 9 ? (sel & 0xF) : (sel & 0xF) == 9 ? 0x80000000u : (sel & 0xF) - 9;   // 0..8, 0x80000000, 1..6
        if ((sel >> 8) % 7 == 0) lab::put32(self, 0x5C, ns);                      // newState == current state
        else if ((sel >> 8) % 5 == 0) lab::put32(self, 0x5C, ns + 1);
        // flag bytes: mostly 0/1 so the "already set / not set" branches both occur
        for (uint32_t off : {0xEFu, 0xF0u, 0xF1u, 0xF2u}) self[off] = (uint8_t)((c.rng.u32() & 3) == 0 ? c.rng.u32() : (c.rng.u32() & 1));
        lab::put32(p8, 0x3C, (c.rng.u32() & 1) ? (c.rng.u32() | 0x400u) : (c.rng.u32() & ~0x400u));
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&HMock);
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ns, a2); }, [&] { return h2::impl::ZItemWeapon_vf171(self, nullptr, ns, a2); });
    }
}
