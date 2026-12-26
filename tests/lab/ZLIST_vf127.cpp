// Differential test: ZLIST_vf127 (0x00444DD0) against the original code. 0x00444DF0 (thiscall, no args) and 0x0043EE40 (__cdecl, one arg) are mocked.
// EAX must be this (compared in full); bit 0 of the flags selects the second call (the other flag bits, including the rest of the low byte, must not).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIST_vf127.cpp"

namespace {
// 0x0043EE40: __cdecl, one argument (the object), caller pops
void __cdecl Free43EE40(void* obj) { lab::rec(0x0043EE40, nullptr, obj); }
} // namespace

LAB_TEST(0x00444DD0, 30, ZLIST_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00444DD0;
    lab::CallMocks cm;
    cm.mock(0x00444DF0, (void*)&lab::MockU32<0x00444DF0>::fn);
    cm.mock(0x0043EE40, (void*)&Free43EE40);
    cm.sites({0x00444DD3, 0x00444DE0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        if (i % 7 == 0) flags = c.rng.below(4);                       // small flags 0..3
        if (i % 11 == 0) flags &= ~1u;                                 // bit 0 clear, other bits random
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZLIST_vf127(self, nullptr, flags); });
    }
}
