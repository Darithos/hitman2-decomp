// Differential test: ZFollowGeom_Init (0x0049BAE0) against the original code. __thiscall(this, a1, a2), RET 8 (a1 unused). The direct call 0x0049BBF0 (__thiscall, 1 stack argument, RET 4)
// is mocked: it logs ECX and the argument (a2, not a1) and then re-points this->0x6E at one of two geometry blocks, so a reimplementation that loaded the geometry pointer before the call
// differs. Each geometry block holds (at +8) a pointer to a transform block; in some cases that block overlaps `this` at this+0x52+k (k = -8..8: the vector then overlaps the destination
// fields this+0x76/0x7A/0x7E, so the load / store order is checked). EAX = the vector address is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZFollowGeom_Init.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_geom[2] = {nullptr, nullptr};
uint32_t __fastcall M49BBF0(void* self, void*, uint32_t a) {
    lab::rec(0x0049BBF0, self, a);
    lab::putp(g_self, 0x6E, g_geom[lab::ret32() & 1]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0049BAE0, 44, ZFollowGeom_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0049BAE0;
    lab::CallMocks cm;
    cm.mock(0x0049BBF0, (void*)&M49BBF0);
    cm.sites({0x0049BAE8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0], geomA[0x20], geomB[0x20], tA[0x40], tB[0x40];
    g_self = self;
    g_geom[0] = geomA;
    g_geom[1] = geomB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geomA, sizeof geomA);
    sc.add(geomB, sizeof geomB);
    sc.add(tA, sizeof tA);
    sc.add(tB, sizeof tB);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geomA, sizeof geomA);
        lab::fill(c.rng, geomB, sizeof geomB);
        lab::fill(c.rng, tA, sizeof tA);
        lab::fill(c.rng, tB, sizeof tB);
        lab::putp(self, 0x6E, (c.rng.below(2) == 0) ? geomA : geomB);
        uint8_t* pa = tA;
        uint8_t* pb = tB;
        if (c.rng.below(3) == 0) pa = self + 0x52 + 4 * (static_cast<int>(c.rng.below(5)) - 2);       // vector overlapping the destination fields
        if (c.rng.below(3) == 0) pb = self + 0x52 + 4 * (static_cast<int>(c.rng.below(5)) - 2);
        lab::putp(geomA, 8, pa - 0x24);                                                                  // [geom+8] + 0x24 = the vector
        lab::putp(geomB, 8, pb - 0x24);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZFollowGeom_Init(self, nullptr, a1, a2); });
    }
}
