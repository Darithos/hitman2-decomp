// Differential test: ZENVIRONMENT_ctor (0x0043A0A0) against the original code. Lab v2: the base constructor 0x00442970 (__thiscall, RET 12 = 3 stack dwords)
// is mocked; it logs `this`, the three arguments (order and values) and the object as it is at the call, then scribbles over every field the constructor
// touches, so the log shows that no store comes BEFORE the call and the post-state that the stores come AFTER it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZENVIRONMENT_ctor.cpp"

namespace {
uint32_t __fastcall ZENVIRONMENT_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00442970, self, a1, a2, a3);
    for (uint32_t off = 0; off <= 0x24; off += 4) lab::g_env.log.push_back(lab::get32(self, off));   // the fields as they are AT the call (no store before it)
    for (uint32_t off = 0; off <= 0x24; off += 4) lab::put32(self, off, lab::ret32());   // the real base constructor writes the vtable and several fields
    return lab::ret32();                                                                  // ignored by the original (it returns `this`)
}
}

LAB_TEST(0x0043A0A0, 50, ZENVIRONMENT_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x0043A0A0;
    lab::CallMocks cm;
    cm.mock(0x00442970, (void*)&ZENVIRONMENT_ctor_BaseMock);
    cm.sites({0x0043A0B4});                                                   // the `call 0x00442970` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];                                         // two different `this` objects: EAX and the self-pointers must follow
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZENVIRONMENT_ctor(self, nullptr, a1, a2, a3); });
    }
}
