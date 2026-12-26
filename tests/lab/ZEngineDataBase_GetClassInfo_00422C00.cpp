// Differential test: ZEngineDataBase_GetClassInfo_00422C00 (0x00422C00) against the original code. Global fixture: 0x006A8C6C holds a POINTER to the head of a chain of mock nodes
// (Scene::globalPtr); chain length (0 = null head), the kind at +4, the two string pointers at +0 and the unaligned one at +0x1F and the +0x14 links are driven per case. The direct
// calls 0x00619070 (a cdecl string compare) are mocked: they log both pointer arguments and return 0 or non-zero (full EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_GetClassInfo_00422C00.cpp"

namespace {
uint32_t __cdecl M619070(const void* a, const void* b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 1u);                            // zero a quarter of the time
}
}

LAB_TEST(0x00422C00, 87, ZEngineDataBase_GetClassInfo_00422C00) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, int);
    const Fn original = (Fn)0x00422C00;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&M619070);
    cm.sites({0x00422C1E, 0x00422C34});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t nodes[6][0x40];
    char name[16] = "abc";
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, nodes, sizeof nodes);
        const uint32_t len = c.rng.below(7);                        // 0 = null head, 1..6 nodes
        const int kind = (int)c.rng.below(3);                       // 0, 1 (the second compare), 2
        for (uint32_t n = 0; n < 6; ++n) {
            lab::putp(nodes[n], 0x14, n + 1 < len ? (void*)nodes[n + 1] : nullptr);
            lab::put32(nodes[n], 0x04, c.rng.below(4) ? (uint32_t)kind : c.rng.below(3));   // mostly the wanted kind, sometimes another one
        }
        sc.globalPtr(0x006A8C6C, len ? (void*)nodes[0] : nullptr, 0);   // the nodes are already a region
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, kind); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZEngineDataBase_GetClassInfo_00422C00(self, nullptr, name, kind); });
    }
}
