// Differential test: FUN_0048d110 (0x0048D110, __thiscall, two stack arguments, RET 8) against the original code. g_pSysInterface fixture (sysif.h).
// Mocks: the DBREAD readers 0x005C1430 / 0x005C1530 / 0x005C1330 (__thiscall, no arg; zero about half of the time), GetSceneCom 0x00422270 (returns the
// block COM: slot 34, 2 args, stores a value (zero sometimes) through the out pointer, which is not logged), RegisterZMsg 0x004206E0 (4 args),
// GeomRefToPtr 0x00424330 (1 arg; zero half of the time, the value is not dereferenced), the ZString destructor 0x005B28D0 (no arg: logs a checksum of
// the 0x80-byte frame buffer instead of its address). The owner geom at +0x6E: slot 48 (1 arg), slot 113 (2 args: fills the whole 0x80-byte buffer, R2).
// this's own vtable: slot 19 is NAKED (logs and returns its entry EAX half of the time: callee-EAX). EAX in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0048d110.cpp"

namespace {
uint32_t __fastcall d110_Com34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name);
    const uint32_t r = lab::ret32();
    if (r & 1) *out = (r & 2) ? 0u : lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall d110_G113(void* self, void*, uint8_t* buf, uint32_t b) {
    lab::rec(113, self, b);
    for (int k = 0; k < 0x80; k += 4) { const uint32_t v = lab::ret32(); memcpy(buf + k, &v, 4); }
    return lab::ret32();
}
uint32_t __fastcall d110_M28D0(const uint8_t* buf, void*) {
    uint32_t h = 2166136261u;
    for (int k = 0; k < 0x80; ++k) h = (h ^ buf[k]) * 16777619u;
    lab::rec(0x005B28D0, nullptr, h);
    return lab::ret32();
}
uint32_t __cdecl d110_S19H(uint32_t eaxIn, void* self) {
    lab::rec(19, self, eaxIn);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void d110_S19() { __asm { push ecx
                                            push eax
                                            call d110_S19H
                                            add  esp, 8
                                            ret } }
} // namespace

LAB_TEST(0x0048D110, 432, FUN_0048d110) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0048D110;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockZ<0x005C1430>::fn);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);
    cm.mock(0x005B28D0, (void*)&d110_M28D0);
    cm.sites({0x0048D123, 0x0048D12D, 0x0048D137, 0x0048D142, 0x0048D14D, 0x0048D15C, 0x0048D16E, 0x0048D180, 0x0048D1A3, 0x0048D1DA, 0x0048D21E,
              0x0048D24E, 0x0048D277, 0x0048D2A5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtS, vtG, vtC;
    vtS.set(19, (void*)&d110_S19);
    vtG.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vtG.set(113, (void*)&d110_G113);
    vtC.set(34, (void*)&d110_Com34);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t G[0x40], C[0x40], R[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(G, sizeof G);
    sc.add(C, sizeof C);
    sc.add(R, sizeof R);
    sys.declare(sc);
    lab::g_retPtrs = {C};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, G, sizeof G);
        lab::fill(c.rng, C, sizeof C);
        lab::fill(c.rng, R, sizeof R);
        sys.fill(c.rng);
        lab::putp(self, 0, vtS.slot);
        lab::putp(self, 0x6E, G);
        lab::putp(G, 0, vtG.slot);
        lab::putp(C, 0, vtC.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, R); }, [&] { return h2::impl::FUN_0048d110(self, nullptr, a1, R); });
    }
}
