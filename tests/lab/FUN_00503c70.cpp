// Differential test: FUN_00503c70 (0x00503C70, thiscall, RET 4) against the original code. The direct call 0x0042BDE0 (stream.read dword into a pointer: __thiscall on the stream, one
// stack argument, RET 4) is mocked at its call site 0x00503C78: it logs ECX (the stream) and the pointer, WRITES a random dword through the pointer and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00503c70.cpp"

namespace {
uint32_t __fastcall M42BDE0(void* stream, void*, uint32_t* dst) {
    lab::rec(0x0042BDE0, stream, dst);
    *dst = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00503C70, 16, FUN_00503c70) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00503C70;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.sites({0x00503C78});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00503c70(self, nullptr, stream); });
    }
}
