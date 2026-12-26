// Differential test: FUN_005eec10 (0x005EEC10) against the original. __thiscall, three stack arguments (RET 0xC). Mock: 0x005B2020 (TRUE REGISTER call: ECX and EDX inputs, plain RET; logs both,
// returns 0 about a third of the time). The record table lives in one arena block; base = [this+0x4A04] points at it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005eec10.cpp"

namespace {
uint32_t __fastcall s_eec10_M(void* ecx, uint32_t edx) { lab::rec(0x005B2020, ecx, edx); const uint32_t r = lab::ret32(); return (r % 3 == 0) ? 0u : r; }
}

LAB_TEST(0x005EEC10, 102, FUN_005eec10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, const char*);
    const Fn original = (Fn)0x005EEC10;
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&s_eec10_M);
    cm.sites({0x005EEC51});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x4B00], heap[0x1000], str[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(heap, sizeof heap);
    sc.add(str, sizeof str);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, heap, sizeof heap);
        lab::fill(c.rng, str, sizeof str);
        const uint32_t sel = c.rng.below(10);
        lab::put32(self, 0x4A04, sel == 0 ? 0u : (uint32_t)(uintptr_t)heap);
        const uint32_t a1 = 0x400, a2 = (sel == 1) ? 0u : 1 + c.rng.below(8);
        for (uint32_t k = 0; k < 8; ++k) lab::put32(heap, a1 + 4 * k, c.rng.below(0x300));       // record offsets relative to base
        const char* s = (sel == 2) ? nullptr : (const char*)str;
        if (sel == 3) str[0] = 0; else if (str[0] == 0) str[0] = 'x';
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, s); }, [&] { return h2::impl::FUN_005eec10(self, nullptr, a1, a2, s); });
    }
}
