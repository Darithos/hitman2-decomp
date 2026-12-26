// Differential test: FUN_00503c60 (0x00503C60, thiscall, RET 4) against the original code. The direct call 0x0042BDC0 (stream.write dword: __thiscall on the stream, one stack argument,
// RET 4) is mocked at its call site 0x00503C68; the mock logs ECX (the stream) and the value (this+4) and returns a random full EAX, which must be the function's EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00503c60.cpp"

LAB_TEST(0x00503C60, 16, FUN_00503c60) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00503C60;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x00503C68});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00503c60(self, nullptr, stream); });
    }
}
