// Differential test: FUN_004885c0 (0x004885C0, __thiscall, one argument, RET 4) against the original code. 0x0042BDC0 (operator<<, __thiscall: ECX = the stream argument, one stack
// argument = the dword [this], RET 4, writes all of EAX) is mocked: it logs ECX and the pushed value and returns a random value, which must come back as EAX unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004885c0.cpp"

LAB_TEST(0x004885C0, 15, FUN_004885c0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004885C0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004885C7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004885c0(self, nullptr, stream); });
    }
}
