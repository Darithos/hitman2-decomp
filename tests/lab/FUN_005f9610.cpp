// Differential test: FUN_005f9610 (0x005F9610, allocate a handle-pool entry and link it after `prev`) against the original code (__thiscall, two stack arguments, RET 8). The callee 0x005F95D0
// (__thiscall, no stack argument, plain RET, returns the index) is a NAKED mock that keeps ECX (the real callee does, the original reuses it) and returns an index chosen by the test, so
// every entry the original touches is inside the pool block. `prev` is driven over: 0, 0x80000000, an ordinary index and the freshly allocated index itself (aliasing). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f9610.cpp"

namespace {
uint32_t g_idx = 1;
uint32_t __cdecl H95D0(void* self) { lab::rec(0x005F95D0, self); return g_idx; }
__declspec(naked) void M95D0() {                // __thiscall, no stack argument, plain RET; ECX preserved
    __asm {
        push ecx
        push ecx
        call H95D0
        add  esp, 4
        pop  ecx
        ret
    }
}
} // namespace

LAB_TEST(0x005F9610, 61, FUN_005f9610) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005F9610;
    lab::CallMocks cm;
    cm.mock(0x005F95D0, (void*)&M95D0);
    cm.sites({0x005F9610});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t pool[0x400];
    lab::Scene sc;
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, pool, sizeof pool);
        g_idx = c.rng.below(0x3F);
        uint32_t prev;
        switch (c.rng.below(5)) {
            case 0: prev = 0; break;
            case 1: prev = 0x80000000u; break;
            case 2: prev = g_idx; break;                                   // alias: prev is the entry just allocated
            default: prev = c.rng.below(0x3F); break;
        }
        const uint32_t data = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pool, prev, data); }, [&] { return h2::impl::FUN_005f9610(pool, nullptr, prev, data); });
    }
}
