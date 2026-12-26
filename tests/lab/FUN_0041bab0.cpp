// Differential test: FUN_0041bab0 (0x0041BAB0, `mov ecx,0x6a8370 ; jmp 0x004243A0`) against the original code. The constructor 0x004243A0 is mocked at the jmp
// site (0x0041BAB5): __thiscall, no stack argument, plain RET (its own `ret`), logs ECX (must be 0x006A8370) and returns a random EAX, which must come back.
// No argument; ECX / EDX junk on entry of the original.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041bab0.cpp"

LAB_TEST(0x0041BAB0, 10, FUN_0041bab0) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x0041BAB0;
    lab::CallMocks cm;
    cm.mock(0x004243A0, (void*)&lab::MockU32<0x004243A0>::fn);          // __thiscall, plain RET
    cm.sites({0x0041BAB5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t pad[0x10];
    lab::Scene sc;
    sc.add(pad, sizeof pad);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, pad, sizeof pad);
        const uint32_t e1 = c.rng.u32(), e2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e1, e2); }, [&] { return h2::impl::FUN_0041bab0(nullptr, nullptr); });
    }
}
