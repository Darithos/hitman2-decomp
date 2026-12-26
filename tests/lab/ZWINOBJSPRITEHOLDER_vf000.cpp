// Differential test: ZWINOBJSPRITEHOLDER_vf000 (0x004020E0) against the original code. 0x005AE5C0 (thiscall, no args) and 0x004029D0 (__cdecl, one arg) are mocked.
// EAX must be this (compared in full); bit 0 of the flags selects the second call (the other flag bits, including the rest of the low byte, must not).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf000.cpp"

namespace {
// 0x004029D0: __cdecl, one argument (the object), caller pops
void __cdecl Free4029D0_vf000(void* obj) { lab::rec(0x004029D0, nullptr, obj); }
} // namespace

LAB_TEST(0x004020E0, 30, ZWINOBJSPRITEHOLDER_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004020E0;
    lab::CallMocks cm;
    cm.mock(0x005AE5C0, (void*)&lab::MockU32<0x005AE5C0>::fn);
    cm.mock(0x004029D0, (void*)&Free4029D0_vf000);
    cm.sites({0x004020E3, 0x004020F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        if (i % 7 == 0) flags = c.rng.below(4);                       // small flags 0..3
        if (i % 11 == 0) flags &= ~1u;                                 // bit 0 clear, other bits random
        if (i % 13 == 0) flags |= 1u;                                  // bit 0 set, other bits random
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf000(self, nullptr, flags); });
    }
}
