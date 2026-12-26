// Differential test: FUN_005d6200 (0x005D6200, __thiscall, one stack argument, RET 4). Mocked callees: 0x005D6250 (thiscall RET 4, writes a node pointer through its argument), 0x005C9380
// (thiscall RET 4, returns the new node), 0x005D6750 (register convention ECX + EDX, RET 0, logger). The nodes are test blocks; node L's [+4] points at a third block M.
// LIMIT: the real callees never run; ECX of 0x005C9380 is passed as in the original (the callee ignores it per the dump).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d6200.cpp"

namespace {
alignas(16) uint8_t g_L[0x20], g_M[0x20], g_N[0x40];
void __fastcall m6250(void* s, void*, uint32_t* out) { lab::rec(0x005D6250, s, (uint32_t)(uintptr_t)out); *out = (uint32_t)(uintptr_t)g_L; }
uint32_t __fastcall m9380(void* s, void*, uint32_t a) { lab::rec(0x005C9380, s, a); return (uint32_t)(uintptr_t)g_N; }
void __fastcall m6750(void* ecx, void* edx) { lab::rec(0x005D6750, ecx, edx); }
}

LAB_TEST(0x005D6200, 74, FUN_005d6200) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005D6200;
    lab::CallMocks cm;
    cm.mock(0x005D6250, (void*)&m6250);
    cm.mock(0x005C9380, (void*)&m9380);
    cm.mock(0x005D6750, (void*)&m6750);
    cm.sites({0x005D6209, 0x005D6212, 0x005D6220});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_L, sizeof g_L);
    sc.add(g_M, sizeof g_M);
    sc.add(g_N, sizeof g_N);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_L, sizeof g_L);
        lab::fill(c.rng, g_M, sizeof g_M);
        lab::fill(c.rng, g_N, sizeof g_N);
        lab::putp(g_L, 4, g_M);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005d6200(self, nullptr, a1); });
    }
}
