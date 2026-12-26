// Differential test: FUN_005eebb0 (0x005EEBB0) against the original code (__thiscall, three stack arguments, RET 0xC): table lookup through the wildcard matcher 0x005B2020 (true register
// convention: ECX = string, EDX = pattern, no stack arguments, plain RET; mocked at its site 0x005EEBEA by a NAKED mock that logs ECX and EDX and returns 0 about a quarter of the time).
// [this+0x4A04] is the table base; entries of the table at base+a1 are offsets into the same data block, the string pointer is the dword at entry+4.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005eebb0.cpp"

namespace {
uint32_t __cdecl seeb_H(uint32_t ecxv, uint32_t edxv) {
    lab::rec(0x005B2020, nullptr, ecxv, edxv);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 1u);
}
__declspec(naked) void seeb_M() { __asm { push edx
                                          push ecx
                                          call seeb_H
                                          add  esp, 8
                                          ret } }
} // namespace

LAB_TEST(0x005EEBB0, 94, FUN_005eebb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005EEBB0;
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&seeb_M);
    cm.sites({0x005EEBEA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x4A10];
    alignas(16) uint8_t data[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(data, sizeof data);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, data, sizeof data);
        const uint32_t a1 = 0x100;
        for (int k = 0; k < 16; ++k) lab::put32(data, a1 + 4 * k, 4 * c.rng.below(0x30));       // offsets (entry + 4 stays inside the block)
        lab::putp(self, 0x4A04, c.rng.below(10) == 0 ? nullptr : data);
        const uint32_t count = c.rng.below(8) == 0 ? 0u : 1u + c.rng.below(6);
        const uint32_t pat = c.rng.u32();
        const uint32_t arg1 = c.rng.below(10) == 0 ? 0u : a1;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg1, count, pat); },
                  [&] { return h2::impl::FUN_005eebb0(self, nullptr, arg1, count, pat); });
    }
}
