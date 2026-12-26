// Differential test: FUN_0049d610 (0x0049D610) against the original code (__thiscall, two stack arguments, RET 8; the SECOND one is the receiver of the direct call 0x005C1430, a __thiscall
// callee without stack arguments). The callee is mocked at its call site 0x0049D617 (logs ECX = a2, returns a random full EAX); the original returns that value and stores it at this->0x7A.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0049d610.cpp"

LAB_TEST(0x0049D610, 33, FUN_0049d610) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0049D610;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);                 // __thiscall, no stack argument (plain RET), full EAX result
    cm.sites({0x0049D617});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        void* const a2 = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));      // only passed on (ECX of the callee), never dereferenced
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0049d610(self, nullptr, a1, a2); });
    }
}
