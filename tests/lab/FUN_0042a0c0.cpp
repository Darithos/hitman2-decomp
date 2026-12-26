// Differential test: FUN_0042a0c0 (0x0042A0C0) against the original code. __stdcall with THREE stack arguments (out pointer, packed value, unused; RET 0xC); ECX is not an input (a random ECX is
// passed on both sides). Global fixture: 0x006A8C64 (g_pSysInterface, a pointer) -> the SysIf block whose +0x98 is the engine object. The direct call 0x00424320 (__thiscall, ONE stack
// argument, mocked at 0x0042A0E0) logs ECX = the engine object and the packed reference ((v & ~7) + 0x60 | 0x40000000). EAX = the stored value = result | (v & 7), 0 when (v & ~7) == 0.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0042a0c0.cpp"

LAB_TEST(0x0042A0C0, 52, FUN_0042a0c0) {
    typedef uint32_t(__stdcall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042A0C0;
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&lab::MockU32<0x00424320, uint32_t>::fn);
    cm.sites({0x0042A0E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t out[0x10];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(out, sizeof out);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, out, sizeof out);
        sys.fill(c.rng);
        uint32_t v = c.rng.u32();
        switch (c.rng.below(6)) {
            case 0: v &= 7u; break;                                   // (v & ~7) == 0: the early return, nothing stored
            case 1: v = (v & ~7u) | 7u; break;
            case 2: v = 0xFFFFFFF8u; break;                           // the +0x60 wraps
            case 3: v = 0xFFFFFFA0u | (v & 7u); break;                // (v & ~7) + 0x60 == 0
            default: break;
        }
        const uint32_t a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(out, v, a3); }, [&] { return h2::impl::FUN_0042a0c0(nullptr, nullptr, out, v, a3); });
    }
}
