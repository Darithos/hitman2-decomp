// Differential test: ZLNKOBJ_ctor (0x0047BAD0) against the original code. Direct calls mocked (callmock.h):
//  * 0x00455100 (base constructor, thiscall, 3 stack args): logs its arguments and scribbles over the WHOLE object (0x108 bytes) with scripted dwords, so every store the original makes
//    after it shows up as a post-state difference when it is moved before the call;
//  * 0x004206E0 (engine data base setting getter, thiscall, 4 stack args): returns a FULL random EAX: the constructor must store only AX, as a WORD ([0xF5] and [0xF7]; [0xF1] and
//    the dword stores around them are unaligned neighbours);
//  * 0x005C2BE0 (matrix initialiser on this+0x24 and this+0x81, thiscall, no args): logs `this` and overwrites 0x38 bytes from its target, which also covers the stores the original makes
//    around the calls ([0x54..0x5C] before the first call, [0x48..0x50] after it, [0xA5..0xAD] after the second), so a moved store is a post-state difference.
// Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block whose +0x98 holds the engine object (tests/lab/sysif.h); read twice.
// EAX = this (full 32 bits compared). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_ctor.cpp"

namespace {
uint32_t __fastcall M455100(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x00455100, self, a, b, d);
    for (size_t k = 0; k < 0x108; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C2BE0(void* self, void*) {
    lab::rec(0x005C2BE0, self);
    for (size_t k = 0; k < 0x38; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047BAD0, 281, ZLNKOBJ_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047BAD0;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&M455100);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.sites({0x0047BAFF, 0x0047BB58, 0x0047BB80, 0x0047BBA9, 0x0047BBBD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x130];                          // object is >= 0x105 bytes; the tail and a second object are guards (EAX must follow ECX)
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        sys.fill(c.rng);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZLNKOBJ_ctor(self, nullptr, a1, a2, a3); });
    }
}
