// Differential test: ZBreath_ctor (0x0042D180) against the original code. Lab v2: the base constructor 0x0042CEE0 (__thiscall, 3 stack args, RET 12) is mocked.
//   The mock logs (this, a1, a2, a3) and fills the whole object with scripted junk, so the zero stores (which come AFTER the call in the original) and the
//   fields that must stay untouched (the other dwords of each 0x20-byte slot) show in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBreath_ctor.cpp"

namespace {
constexpr size_t kObj = 0x140;                                          // the original writes up to 0x12F
uint32_t __fastcall ZBreath_ctor_Base(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x0042CEE0, self, a1, a2, a3);
    for (size_t off = 0; off < kObj; off += 4) lab::put32(self, off, lab::ret32());
    return lab::ret32();                                                // the real callee returns `this`; the caller ignores it
}
}

LAB_TEST(0x0042D180, 61, ZBreath_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x0042D180;
    lab::CallMocks cm;
    cm.mock(0x0042CEE0, (void*)&ZBreath_ctor_Base);
    cm.sites({0x0042D194});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][kObj + 0x10];                            // two different `this` objects: EAX must follow the pointer (and a guard tail past the end)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();      // three distinct values: the argument order is checked through the call log
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return h2::impl::ZBreath_ctor(self, nullptr, a1, a2, a3); });
    }
}
