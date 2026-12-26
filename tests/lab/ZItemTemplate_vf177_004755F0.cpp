// Differential test: ZItemTemplate_vf177_004755F0 (0x004755F0) against the original code. A bare `jmp 0x00472f40` (callee RET 4 = one stack argument): the site is rewritten
// to a mock that logs ECX and the argument and returns a scripted full EAX. Compared: EAX, call log, post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemTemplate_vf177_004755F0.cpp"

LAB_TEST(0x004755F0, 5, ZItemTemplate_vf177_004755F0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004755F0;
    lab::CallMocks cm;
    cm.mock(0x00472F40, (void*)&lab::MockU32<0x00472F40, uint32_t>::fn);
    cm.sites({0x004755F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZItemTemplate_vf177_004755F0(self, nullptr, a1); });
    }
}
