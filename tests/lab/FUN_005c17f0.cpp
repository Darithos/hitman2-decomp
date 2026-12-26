// Differential test: FUN_005c17f0 (0x005C17F0): two calls of the 64-bit multiply helper 0x005A2380 (__stdcall, four dword arguments, RET 0x10, returns EDX:EAX; call sites 0x005C1801 and 0x005C180F):
// (key, 0, 0x9E3779B9, 0xFFFFFFFF) then (low dword of the first result, 0, this->8, 0); EAX = the EDX of the second result. The mock logs its four arguments and returns a random 64-bit value, so
// the argument order, the dropped EDX of the first call, the re-read capacity and `mov eax,edx` are all compared. The capacity field is re-written by the first mock call some of the time (the
// original reads it AFTER the first call).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c17f0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint64_t __stdcall M5A2380(uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(0x005A2380, nullptr, a, b, c2, d);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(g_self, 8, lab::ret32());
    const uint32_t lo = lab::ret32();
    const uint32_t hi = lab::ret32();
    return (static_cast<uint64_t>(hi) << 32) | lo;
}
} // namespace

LAB_TEST(0x005C17F0, 42, FUN_005c17f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005C17F0;
    lab::CallMocks cm;
    cm.mock(0x005A2380, (void*)&M5A2380);
    cm.sites({0x005C1801, 0x005C180F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t key = (i & 7) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005c17f0(self, nullptr, key); });
    }
}
