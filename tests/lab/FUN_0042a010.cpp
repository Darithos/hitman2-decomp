// Differential test: FUN_0042a010 (0x0042A010, __thiscall(x), RET 4) against the original code. The packed fields this+0x19 (count) and this+0x1D (array base) describe a dword array; the
// scan starts at base+0x10. 0x0042A070 (__thiscall, RET 8) and 0x0042A0C0 (__stdcall, RET 12, ECX never read) are mocked and log their arguments. Dwords at index >= count have bit 0 set
// (the inner loop stops there), inside the array the low bit is random (the original tests only the low BYTE's bit 0). count 0..4 skips the loops (EAX = base). Full EAX compared.
// Alignment filler of the original (lea ebx,[ebx] / mov edi,edi) is executed by the original and not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0042a010.cpp"

namespace {
uint32_t __stdcall T2a010Helper(uint32_t addr, uint32_t val, uint32_t x) {
    lab::rec(0x0042A0C0, nullptr, addr, val, x);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042A010, 90, FUN_0042a010) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042A010;
    lab::CallMocks cm;
    cm.mock(0x0042A070, (void*)&lab::MockU32<0x0042A070, uint32_t, uint32_t>::fn);
    cm.mock(0x0042A0C0, (void*)&T2a010Helper);
    cm.sites({0x0042A036, 0x0042A04C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint32_t arr[64];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        const uint32_t count = c.rng.below(44);
        for (uint32_t k = count; k < 64; ++k) arr[k] |= 1u;
        lab::put32(self, 0x19, count);
        lab::putp(self, 0x1D, arr);
        const uint32_t x = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, x); }, [&] { return h2::impl::FUN_0042a010(self, nullptr, x); });
    }
}
