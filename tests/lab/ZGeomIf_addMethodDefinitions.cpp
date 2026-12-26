// Differential test: ZGeomIf::addMethodDefinitions (0x0058A680) against the original code. The 46 direct calls to registerCallMethod 0x0058A640 (__thiscall, one stack
// argument, RET 4) are mocked with a __fastcall mock that logs ECX and the method address. The mock clears the list's "enabled" byte (+0xC) after a scripted number of
// calls (a countdown kept in the list block itself, +0x20, so the Scene restores it between the two runs), which drives the exit after every one of the 46 calls.
// The original is called through lab::EaxThunk: the first exit returns the caller's EAX with AL = 0.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZGeomIf_addMethodDefinitions.cpp"

namespace {
alignas(16) uint8_t GAMD_self[0x40];
alignas(16) uint8_t GAMD_list[0x40];

uint32_t __fastcall GAMD_MRegister(void* self, void* /*edx*/, uint32_t fn) {      // registerCallMethod 0x0058A640 (RET 4)
    lab::rec(0x0058A640, self, fn);
    const uint32_t n = lab::get32(GAMD_list, 0x20);
    if (n != 0) {
        lab::put32(GAMD_list, 0x20, n - 1);
        if (n == 1) GAMD_list[0xC] = 0;                                          // the countdown ends: the next test of +0xC exits
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0058A680, 1041, ZGeomIf_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                            // RET 4; EAX compared in full (entry EAX through the thunk)
    lab::EaxThunk th(0x0058A680);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0058A640, (void*)&GAMD_MRegister);
    cm.sites({0x0058A698, 0x0058A6AF, 0x0058A6C6, 0x0058A6DD, 0x0058A6F4, 0x0058A70B, 0x0058A722, 0x0058A739, 0x0058A750, 0x0058A767,
              0x0058A77E, 0x0058A795, 0x0058A7AC, 0x0058A7C3, 0x0058A7DA, 0x0058A7F1, 0x0058A808, 0x0058A81F, 0x0058A836, 0x0058A84D,
              0x0058A864, 0x0058A87B, 0x0058A892, 0x0058A8A9, 0x0058A8C0, 0x0058A8D7, 0x0058A8EE, 0x0058A905, 0x0058A91C, 0x0058A933,
              0x0058A94A, 0x0058A961, 0x0058A978, 0x0058A98F, 0x0058A9A6, 0x0058A9BD, 0x0058A9D4, 0x0058A9EB, 0x0058AA02, 0x0058AA15,
              0x0058AA28, 0x0058AA3B, 0x0058AA4E, 0x0058AA61, 0x0058AA74, 0x0058AA87});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    lab::Scene sc;
    sc.add(GAMD_self, sizeof GAMD_self);
    sc.add(GAMD_list, sizeof GAMD_list);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, GAMD_self, sizeof GAMD_self);
        lab::fill(c.rng, GAMD_list, sizeof GAMD_list);
        const uint32_t pick = c.rng.below(8);
        if (pick == 0) GAMD_list[0xC] = 0;                                       // disabled at entry: the caller's EAX comes back with AL = 0
        else if (GAMD_list[0xC] == 0) GAMD_list[0xC] = (uint8_t)(1 + c.rng.below(255));
        // countdown: 0 = never cleared (all 46 calls), 1..46 = cleared by that call (exit after it), 47+ = never reached
        lab::put32(GAMD_list, 0x20, pick == 1 ? 0u : pick == 2 ? 46u : pick == 3 ? 47u + c.rng.below(10) : c.rng.below(47));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(GAMD_self, GAMD_list); }, [&] { return h2::impl::ZGeomIf_addMethodDefinitions(GAMD_self, k, GAMD_list); });
    }
}
