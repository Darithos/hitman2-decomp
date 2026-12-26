// Differential test: FUN_00480400 (0x00480400, __thiscall, no argument, plain RET) against the original code. 0x0046F9B0 (__thiscall, no stack argument, plain RET, reads ECX first;
// ECX = this+4) is mocked, logs ECX and returns a random value, which must come back as EAX unchanged (the original writes no EAX after the call); the dword at this+0x51 (unaligned)
// is cleared. EAX is compared in full, the object after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00480400.cpp"

LAB_TEST(0x00480400, 20, FUN_00480400) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00480400;
    lab::CallMocks cm;
    cm.mock(0x0046F9B0, (void*)&lab::MockU32<0x0046F9B0>::fn);
    cm.sites({0x00480406});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00480400(self, nullptr); });
    }
}
