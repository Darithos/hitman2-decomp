// Differential test: ZActor_vf344 (0x00469A70) against the original code. Lab v2: the direct call 0x00463580 (thiscall, 1 stack arg, RET 4) is mocked.
// this+0x4CF (the id) is kept small so that the dword table lookup `[this + id*4 + 0x4BB]` stays inside the mock block. The four table entries (16 bytes each at +0x4D3:
// id, key, used, junk) are set so that every test of the three-part condition fails in turn and every entry can be the one that matches.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf344.cpp"

LAB_TEST(0x00469A70, 98, ZActor_vf344) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00469A70;
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockVoid<9>::fn);                                     // 0x24 (result unused: the caller returns 0)
    lab::CallMocks cm;
    cm.mock(0x00463580, (void*)&lab::MockU32<0x00463580, uint32_t>::fn);         // thiscall, 1 stack arg, full EAX result
    cm.sites({0x00469AB7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x600];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t id = (c.rng.below(6) == 0) ? 0u : 1u + c.rng.below(40);
        lab::put32(self, 0x4CF, id);
        uint32_t key = c.rng.u32();
        if (c.rng.below(3) == 0) key = c.rng.below(8);
        const unsigned want = c.rng.below(6);                                    // 0..3: this entry is a full match, 4/5: no entry matches fully
        for (unsigned e = 0; e < 4; ++e) {
            const size_t base = 0x4D3 + 16 * e;
            const uint32_t used = (c.rng.below(4) == 0) ? 0u : (c.rng.u32() | 1u);
            uint32_t eid = (c.rng.below(2) == 0) ? id : 1u + c.rng.below(40);
            uint32_t ekey = (c.rng.below(2) == 0) ? key : c.rng.below(8);
            if (e == want) { eid = id; ekey = key; }
            lab::put32(self, base, eid);
            lab::put32(self, base + 4, ekey);
            lab::put32(self, base + 8, e == want ? (c.rng.u32() | 1u) : used);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::ZActor_vf344(self, nullptr, key); });
    }
}
