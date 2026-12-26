// Differential test: FUN_005eaaa0 (0x005EAAA0) against the original code. __thiscall, one stack argument (value), RET 4, EAX = &data[count]. Array {data this+0, capacity this+4 (0..6),
// count this+8 (0..capacity)}: count < capacity pushes in place, count == capacity grows (allocation 0x005D4FD0, cdecl, 1 argument, mocked at 0x005EAABA; copy loop; free 0x005F4400, cdecl,
// 1 argument, mocked at 0x005EAAE1; capacity doubled). The allocation always returns a test block (a null result would be written through).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005eaaa0.cpp"

namespace {
alignas(16) uint8_t kaaa0_old[0x80], kaaa0_new[0x100], kaaa0_self[0x20];
uint32_t __cdecl kaaa0_Alloc(uint32_t a) { lab::rec(0x005D4FD0, nullptr, a); return (uint32_t)(uintptr_t)kaaa0_new; }
uint32_t __cdecl kaaa0_Free(uint32_t a) { lab::rec(0x005F4400, nullptr, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x005EAAA0, 107, FUN_005eaaa0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005EAAA0;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&kaaa0_Alloc);
    cm.mock(0x005F4400, (void*)&kaaa0_Free);
    cm.sites({0x005EAABA, 0x005EAAE1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(kaaa0_old, sizeof kaaa0_old);
    sc.add(kaaa0_new, sizeof kaaa0_new);
    sc.add(kaaa0_self, sizeof kaaa0_self);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, kaaa0_old, sizeof kaaa0_old);
        lab::fill(c.rng, kaaa0_new, sizeof kaaa0_new);
        lab::fill(c.rng, kaaa0_self, sizeof kaaa0_self);
        const uint32_t cap = c.rng.u32() % 7;
        const uint32_t count = (c.rng.u32() % 3 == 0) ? cap : (cap ? c.rng.u32() % cap : 0);
        lab::putp(kaaa0_self, 0, kaaa0_old);
        lab::put32(kaaa0_self, 4, cap);
        lab::put32(kaaa0_self, 8, count);
        const uint32_t value = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(kaaa0_self, nullptr, value); },
                  [&] { return h2::impl::FUN_005eaaa0(kaaa0_self, nullptr, value); });
    }
}
