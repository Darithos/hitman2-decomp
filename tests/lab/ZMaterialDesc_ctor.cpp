// Differential test: ZMaterialDesc_ctor (0x00445760) against the original code. The base constructor 0x00455100 (thiscall, 3 stack args, RET 12) and the helper 0x00445940 (thiscall,
// no args) are mocked. Both mocks WRITE random dwords into every field the constructor itself stores (+0, +0x18..+0x40) and return a random EAX: the post-state shows that the
// constructor's own stores happen after the base constructor (vtable and the nine zeroes) and the last two (+0x28, +0x2C) after the helper, and the full EAX shows that this (not a
// callee result) is returned. The MSVC 6 exception frame (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMaterialDesc_ctor.cpp"

namespace {
void scribble(void* self) {
    static const uint32_t offs[] = {0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40};
    for (uint32_t o : offs) lab::put32(self, o, lab::ret32());
}
uint32_t __fastcall M455100(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x00455100, self, a, b, d);
    scribble(self);
    return lab::ret32();
}
uint32_t __fastcall M445940(void* self, void*) {
    lab::rec(0x00445940, self);
    scribble(self);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00445760, 129, ZMaterialDesc_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00445760;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&M455100);
    cm.mock(0x00445940, (void*)&M445940);
    cm.sites({0x0044578F, 0x004457BD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x60];                           // the object is 0x44 bytes; the rest is a guard (nothing beyond +0x44 may change)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZMaterialDesc_ctor(self, nullptr, a1, a2, a3); });
    }
}
