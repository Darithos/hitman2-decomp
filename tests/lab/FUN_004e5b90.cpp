// Differential test: FUN_004e5b90 (0x004E5B90, __thiscall, no argument, plain RET) against the original code. [this+0x8C] holds an object pointer (null in a third of the cases):
// when set, 0x005CB8A0 (__thiscall on it, no stack argument; site 0x004E5BA0) and 0x004029D0 (operator_delete, __cdecl, one argument; site 0x004E5BA6) are called; then the pointer and the byte
// +0x139 are cleared and 0x0042C3A0 (Deactivate: __thiscall, two stack arguments, RET 8; site 0x004E5BC5) is called with (0x10, 0): its random full EAX must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004e5b90.cpp"

namespace {
uint32_t __cdecl MDel(uint32_t p) {
    lab::rec(0x004029D0u, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004E5B90, 61, FUN_004e5b90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004E5B90;
    lab::CallMocks cm;
    cm.mock(0x005CB8A0, (void*)&lab::MockU32<0x005CB8A0>::fn);
    cm.mock(0x004029D0, (void*)&MDel);
    cm.mock(0x0042C3A0, (void*)&lab::MockU32<0x0042C3A0, uint32_t, uint32_t>::fn);
    cm.sites({0x004E5BA0, 0x004E5BA6, 0x004E5BC5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0x8C, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004e5b90(self, nullptr); });
    }
}
