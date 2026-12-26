// Differential test: ZAllocMany_ctor (0x0045FE10) against the original code. Lab v2: the base constructor 0x0043EFB0 (__thiscall, RET 12 = 3 stack dwords) is mocked; it logs `this`,
// the three arguments (order and values) and the fields the object holds AT the call (+0x00, +0x5C..+0x6C, +0x70), then scribbles random dwords over the whole 0x80-byte object, so the
// post-state shows that the stores of the original come AFTER the call, that the +0x72 store is exactly one byte, and that nothing else is written.
// The full EAX is compared (the original returns `this`; two different objects, so EAX must follow the pointer).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_ctor.cpp"

namespace {
uint32_t __fastcall ZAllocMany_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x0043EFB0, self, a1, a2, a3);
    for (unsigned off : {0x00u, 0x5Cu, 0x60u, 0x64u, 0x68u, 0x6Cu, 0x70u, 0x72u}) lab::g_env.log.push_back(lab::get32(self, off));   // AT the call (no store before it)
    for (unsigned off = 0; off < 0x80; off += 4) lab::put32(self, off, lab::ret32());
    return lab::ret32();                                               // ignored by the original (it returns `this`)
}
} // namespace

LAB_TEST(0x0045FE10, 57, ZAllocMany_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x0045FE10;
    lab::CallMocks cm;
    cm.mock(0x0043EFB0, (void*)&ZAllocMany_ctor_BaseMock);
    cm.sites({0x0045FE24});                                            // the `call 0x0043efb0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x80];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZAllocMany_ctor(self, nullptr, a1, a2, a3); });
    }
}
