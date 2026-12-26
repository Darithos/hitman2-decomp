// Differential test: ZSTDOBJ_ctor (0x00455100) against the original code. The only call (0x0043BAF0 = ZGEOM_ctor, __thiscall, RET 12 = 3 stack dwords, ECX = this) is mocked:
// both sides log its `this` and all three arguments (distinct random values, so a swapped order shows up) and the scripted EAX of the mock is ignored by the original
// (it does `mov eax, esi`): the result must be the `this` pointer. The vtable store (this+0 = 0x00646078) is compared in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSTDOBJ_ctor.cpp"

LAB_TEST(0x00455100, 37, ZSTDOBJ_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);          // RET 0xC; EAX = this
    const Fn original = (Fn)0x00455100;
    lab::CallMocks cm;
    cm.mock(0x0043BAF0, (void*)&lab::MockU32<0x0043BAF0, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00455114});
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
                  [&] { return h2::impl::ZSTDOBJ_ctor(self, nullptr, a, b, cc); });
    }
}
