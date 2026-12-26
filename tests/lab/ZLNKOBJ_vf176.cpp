// Differential test: ZLNKOBJ_vf176 (0x0047C500) against the original code. Lab v2: the direct call 0x005C9B70 is mocked (tests/lab/callmock.h); slot 180 is a vtable mock.
// EAX is compared on all three paths (neither handle set: the caller's EAX on entry, supplied through lab::EaxThunk).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZLNKOBJ_vf176.cpp"

LAB_TEST(0x0047C500, 89, ZLNKOBJ_vf176) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x0047C500);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(180, (void*)&lab::MockU32<180, uint32_t, void*>::fn);
    lab::CallMocks cm;
    cm.mock(0x005C9B70, (void*)&lab::MockU32<0x005C9B70>::fn);
    cm.sites({0x0047C524, 0x0047C543});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t other[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0, vt.slot);
        lab::putp(other, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(other, 0x5C, 0);
        if (c.rng.below(3) == 0) lab::put32(other, 0x60, 0);
        void* const arg = (c.rng.below(10) == 0) ? (void*)self : (void*)other;         // also other == this
        const uint32_t k = c.rng.u32();                                                // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZLNKOBJ_vf176(self, k, arg); });
    }
}
