// Differential test: Z2DOBJ_ctor (0x0042C840) against the original code. Lab v2: the base constructor 0x00455100 (__thiscall, RET 12 = 3 stack dwords) is mocked; it logs `this`,
// the three arguments (order and values) and the dwords the object holds AT the call (+0x00 and +0x18), then scribbles over the whole 0x20-byte base object like a real
// ZSTDOBJ constructor, so the post-state shows that the stores of the original come AFTER the call, that the +0x18 store is exactly one byte, and that nothing else is written.
// The full EAX is compared (the original returns `this`; two different objects, so EAX must follow the pointer).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/Z2DOBJ_ctor.cpp"

namespace {
uint32_t __fastcall Z2DOBJ_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00455100, self, a1, a2, a3);
    lab::g_env.log.push_back(lab::get32(self, 0x00));                  // the fields as they are AT the call (no store before it)
    lab::g_env.log.push_back(lab::get32(self, 0x18));
    for (unsigned off = 0; off < 0x20; off += 4) lab::put32(self, off, lab::ret32());      // the real base constructor writes its own vtable and fields up to +0x1B
    return lab::ret32();                                               // ignored by the original (it returns `this`)
}
} // namespace

LAB_TEST(0x0042C840, 41, Z2DOBJ_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x0042C840;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&Z2DOBJ_ctor_BaseMock);
    cm.sites({0x0042C854});                                            // the `call 0x00455100` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::Z2DOBJ_ctor(self, nullptr, a1, a2, a3); });
    }
}
