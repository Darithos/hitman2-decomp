// Differential test: ZBOUND_ctor (0x0042F490) against the original code. The only call (0x00455100 = ZSTDOBJ_ctor, __thiscall, RET 12 = 3 stack dwords, ECX = this) is mocked:
// both sides log its `this` and all three arguments (distinct random values, so a swapped order shows up) and the scripted EAX of the mock is ignored by the original
// (it does `mov eax, esi`): the result must be the `this` pointer. The vtable store (this+0 = 0x00640100) is compared in the post-state; the mock also scribbles over
// this+0 so a store that happened BEFORE the call (or never) shows up.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBOUND_ctor.cpp"

namespace {
uint32_t __fastcall ZBOUND_ctor_M455100(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x00455100, self, a, b, c);
    lab::put32(self, 0, 0x00646078u);                                // what the real base constructor stores; the derived constructor overwrites it afterwards
    return lab::ret32();
}
}

LAB_TEST(0x0042F490, 37, ZBOUND_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);          // RET 0xC; EAX = this
    const Fn original = (Fn)0x0042F490;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&ZBOUND_ctor_M455100);
    cm.sites({0x0042F4A4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];                                // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc); },
                  [&] { return h2::impl::ZBOUND_ctor(self, nullptr, a, b, cc); });
    }
}
