// Differential test: FUN_004d8cf0 (0x004D8CF0, __thiscall + 1 stack argument, RET 4) against the original code. 0x0042BDC0 (operator<<: __thiscall on the stream, one stack argument, RET 4,
// returns the stream in all of EAX) is mocked at both call sites; the mock logs ECX and the value pushed (so the order, the receiver and the dword read before/after the flags store are
// compared) and returns a random EAX, of which the reimplementation must keep bits 8..31 and set the low byte to 1. The flags dword this+8 (bit 6 cleared) is compared as memory.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d8cf0.cpp"

LAB_TEST(0x004D8CF0, 46, FUN_004d8cf0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D8CF0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004D8D07, 0x004D8D12});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if ((i & 3) == 0) { uint32_t v = 0xFFFFFFFFu; memcpy(self + 8, &v, 4); }       // bit 6 set
        if ((i & 3) == 1) { uint32_t v = 0u; memcpy(self + 8, &v, 4); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d8cf0(self, nullptr, stream); });
    }
}
