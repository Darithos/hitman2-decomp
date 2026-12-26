// Differential test: ZSNDOBJ_vf087 (0x00454E70) against the original code. The direct call 0x0043E7D0 (__stdcall, 2 args) is mocked, slots 127 and 10 are vtable mocks,
// global fixture: the two WORDS 0x006AB544 / 0x006AB546 (one 4-byte fixture) compared against the low word of the message (junk above it).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSNDOBJ_vf087.cpp"

namespace {
uint32_t __fastcall M43E7D0(void* s, void*, uint32_t a, uint32_t b) {      // __thiscall like the real ZGEOM_vf087: ECX = the caller's this, logged
    lab::rec(0x0043E7D0, s, a, b);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00454E70, 99, ZSNDOBJ_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00454E70;
    lab::MockVT vt;
    vt.set(127, (void*)&lab::MockVoid<127, uint32_t>::fn);
    vt.set(10, (void*)&lab::MockVoid<10, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x0043E7D0, (void*)&M43E7D0);
    cm.sites({0x00454E7E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006AB544, 4);                                      // word 0x6AB544 and word 0x6AB546
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        const uint16_t w544 = sc.getG<uint16_t>(0x006AB544), w546 = sc.getG<uint16_t>(0x006AB546);
        if (c.rng.below(4) == 0) sc.setG<uint16_t>(0x006AB546, w544);     // both globals equal: the first compare wins
        uint16_t id;
        switch (c.rng.below(5)) { case 0: id = 0x802; break; case 1: id = w546; break; case 2: id = w544; break; case 3: id = sc.getG<uint16_t>(0x006AB546); break; default: id = (uint16_t)c.rng.u32(); }
        const uint32_t msg = (c.rng.u32() & 0xFFFF0000u) | id;
        const uint32_t param = c.rng.u32();
        void* const thisp = (id == 0x802 && c.rng.below(5) == 0) ? nullptr : self;           // the null-this guard of the 0x802 branch
        lab::Both(c, sc, c.rng.u32(), [&] { return original(thisp, msg, param); }, [&] { return h2::impl::ZSNDOBJ_vf087(thisp, nullptr, msg, param); });
    }
}
