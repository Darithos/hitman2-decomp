// Differential test: FUN_00413190 (0x00413190, plain RET, __thiscall) against the original. The base constructor 0x00410C70 (__thiscall, one stack argument = 2, RET 4; site 0x00413195) is mocked and
// logs ECX and the argument; the 0xB0-byte object is random before the call and compared afterwards (the dword stores overlap at unaligned offsets, so the store ORDER is part of the post-state:
// +0x8F..+0xA3 are 4 bytes apart). EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00413190.cpp"

LAB_TEST(0x00413190, 91, FUN_00413190) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00413190;
    lab::CallMocks cm;
    cm.mock(0x00410C70, (void*)&lab::MockU32<0x00410C70, uint32_t>::fn);
    cm.sites({0x00413195});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00413190(self, nullptr); });
    }
}
