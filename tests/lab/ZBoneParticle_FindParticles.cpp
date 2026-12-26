// Differential test: ZBoneParticle_FindParticles (0x0042D020), __thiscall, two stack arguments, RET 8. g_pSysInterface is the lab::SysIf fixture ([sys+0x98] = engine object); the direct call 0x00424300 (thiscall, one stack
// argument, ECX = the engine object; mocked at 0x0042D036) returns a value from a pool of 4. The object holds a count (0..6, 0 = the unsigned `jbe` exit) and a pointer to a table of record pointers (records hold two pool
// values at +0xC / +0x10), so first-match, key-only match, a2-only match, no match and the empty table are all driven. EAX = index or -1, compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoneParticle_FindParticles.cpp"

namespace {
uint32_t __fastcall M424300(void* self, void*, uint32_t a) {
    lab::rec(0x00424300, self, a);
    return lab::ret32() % 4u;
}
} // namespace

LAB_TEST(0x0042D020, 77, ZBoneParticle_FindParticles) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042D020;
    lab::CallMocks cm;
    cm.mock(0x00424300, (void*)&M424300);
    cm.sites({0x0042D036});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t tbl[0x40];
    alignas(16) uint8_t recs[6][0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    for (auto& r : recs) sc.add(r, sizeof r);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tbl, sizeof tbl);
        sys.fill(c.rng);
        for (auto& r : recs) {
            lab::fill(c.rng, r, sizeof r);
            lab::put32(r, 0x10, c.rng.below(4));
            lab::put32(r, 0xC, c.rng.below(4));
        }
        const uint32_t n = c.rng.below(7);
        lab::put32(self, 0x1C, n);
        lab::putp(self, 0x20, tbl);
        for (uint32_t k = 0; k < 6; ++k) lab::putp(tbl, 4 * k, recs[k]);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.below(4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZBoneParticle_FindParticles(self, nullptr, a1, a2); });
    }
}
