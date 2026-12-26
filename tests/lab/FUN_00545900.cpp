// Differential test: FUN_00545900 (0x00545900) against the original code. __thiscall, no stack argument, plain RET. 0x005C2BE0 (__thiscall on this+0x67, no stack argument, plain RET) is
// mocked at its call site 0x00545926 (MockU32: the call log shows ECX = this+0x67; the real callee writes through it, the mock does not). EAX = this is compared in full; the post-state
// of the whole object shows a wrong offset, width or value of any store (the object is random bytes, 0x90 of them).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00545900.cpp"

LAB_TEST(0x00545900, 47, FUN_00545900) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00545900;
    lab::CallMocks cm;
    cm.mock(0x005C2BE0, (void*)&lab::MockU32<0x005C2BE0>::fn);
    cm.sites({0x00545926});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00545900(self, nullptr); });
    }
}
