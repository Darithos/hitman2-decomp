// Differential test: FUN_005787c0 (0x005787C0, __thiscall, ONE stack argument a1 that is never read, RET 4; 107 bytes) against the original.
// g_pSysInterface: the SysIf fixture (engine object at +0x98, logged as ECX of the three direct callees).
// Mocks (sites from the .calls.txt): 0x00422270 (0x005787D0; thiscall, no stack argument) logs ECX and returns the block O; O's MockVT slot 34 ([vtable+0x88],
// TWO stack arguments, pops 8 by the original's frame) logs ECX, the name pointer (0x00684EB4) and the local's current value, writes a scripted dword into the
// local 3 times out of 4 (an out-parameter: INFERRED from the original zeroing it and reading it back, the callee's bytes are not read: receiver unknown) and
// returns random; 0x00424330 (0x00578801), 0x00424310 (0x00578818) and 0x00521550 (0x00578820) are thiscall RET 4 (their tail targets' RET 4) and log ECX +
// the argument and return scripted dwords (0x00424330's result reaches 0x00521550 as ECX: compared through its log). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005787c0.cpp"

namespace {
uint8_t* g_vcp87O = nullptr;
uint32_t __fastcall vcp87_M422270(void* ecx, void*) {
    lab::rec(0x00422270, ecx);
    return (uint32_t)(uintptr_t)g_vcp87O;
}
uint32_t __fastcall vcp87_V34(void* ecx, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, ecx, name, *out);
    if (lab::ret32() % 4 != 0) *out = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005787C0, 107, FUN_005787c0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005787C0;
    alignas(16) uint8_t self[0x40], O[0x20];
    g_vcp87O = O;
    lab::SysIf sys;
    lab::MockVT vtO;
    vtO.set(34, (void*)&vcp87_V34);
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&vcp87_M422270);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00521550, (void*)&lab::MockU32<0x00521550, uint32_t>::fn);
    cm.sites({0x005787D0, 0x00578801, 0x00578818, 0x00578820});
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(O, sizeof O);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, O, sizeof O);
        lab::putp(O, 0, vtO.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, a1); },
                  [&] { return h2::impl::FUN_005787c0(self, nullptr, a1); });
    }
}
