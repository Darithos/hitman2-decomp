// Differential test: FUN_005dd3a0 (0x005DD3A0) against the original code: __thiscall, no stack argument, plain RET. A dword-array container {data +0, count +4}: the allocator 0x005D4FD0 (__cdecl,
// one argument = 8 * count, mocked at 0x005DD3B4) hands out a fixed new block, the elements are copied one by one, then the old block is freed through 0x005F4400 (__cdecl, one argument, mocked at 0x005DD3D8;
// the mock returns a full random EAX which the function must return) and the count is doubled. Counts 0 (loop skipped), 1, 2 and up to 16; old and new blocks are compared afterwards.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dd3a0.cpp"

namespace {
alignas(16) uint8_t g_self[16];
alignas(16) uint8_t g_old[0x80];
alignas(16) uint8_t g_new[0x100];
uint32_t __cdecl M5D4FD0(uint32_t bytes) { lab::rec(0x005D4FD0, nullptr, bytes); return (uint32_t)(uintptr_t)g_new; }
uint32_t __cdecl M5F4400(uint32_t p) { lab::rec(0x005F4400, nullptr, p); return lab::ret32(); }
}

LAB_TEST(0x005DD3A0, 71, FUN_005dd3a0) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005DD3A0;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&M5D4FD0);
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005DD3B4, 0x005DD3D8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_old, sizeof g_old);
    sc.add(g_new, sizeof g_new);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_old, sizeof g_old);
        lab::fill(c.rng, g_new, sizeof g_new);
        static const uint32_t counts[] = {0, 1, 2, 3, 5, 8, 16, 31};
        lab::put32(g_self, 0, (uint32_t)(uintptr_t)g_old);
        lab::put32(g_self, 4, counts[c.rng.below(8)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self); }, [&] { return h2::impl::FUN_005dd3a0(g_self, nullptr); });
    }
}
