// Differential test: FUN_0060ec90 (0x0060EC90) against the original code. __thiscall, three stack arguments (RET 0xC), EAX = the dword loaded from a3+8.
// 0x005C2080 (ECX = destination, EDX = source, plain RET, copies 9 dwords with `rep movsd`) is mocked at its call site (0x0060EC9A) by a __fastcall(ecx, edx) that logs both
// registers and performs the same forward dword copy. a1 / a2 / a3 are sometimes separate blocks, sometimes pointers INTO `self` (overlapping source / destination,
// so the original's interleaved load / store order is observable).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0060ec90.cpp"

namespace {
void __fastcall M5C2080(void* ecx, void* edx) {
    lab::rec(0x005C2080, ecx, edx);
    uint32_t* d = static_cast<uint32_t*>(ecx);
    const uint32_t* s = static_cast<const uint32_t*>(edx);
    for (int i = 0; i < 9; ++i) d[i] = s[i];               // forward dword copy, like rep movsd (DF = 0)
}
} // namespace

LAB_TEST(0x0060EC90, 61, FUN_0060ec90) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*, const void*);
    const Fn original = (Fn)0x0060EC90;
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.sites({0x0060EC9A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100], b1[0x60], b2[0x40], b3[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(b1, sizeof b1);
    sc.add(b2, sizeof b2);
    sc.add(b3, sizeof b3);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, b1, sizeof b1);
        lab::fill(c.rng, b2, sizeof b2);
        lab::fill(c.rng, b3, sizeof b3);
        const void* a1 = b1;
        const void* a2 = b2;
        const void* a3 = b3;
        if (c.rng.below(4) == 0) a1 = self + 4 * c.rng.below(0x18);         // up to self+0x5C, 36 bytes still inside the 0x100 block
        if (c.rng.below(4) == 0) a2 = self + 4 * c.rng.below(0x30);
        if (c.rng.below(4) == 0) a3 = self + 4 * c.rng.below(0x30);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_0060ec90(self, nullptr, a1, a2, a3); });
    }
}
