// Differential test: ZEngineDataBase_CreateGeomClassInfoData (0x00422B70) against the original code. The caller's EAX (entryEax) is set per case through lab::EaxThunk.
// Lab v2: the cdecl call 0x00619070 (__strcmpi) is mocked (zero about half of the time) and the mock logs both arguments (string pointer values, not bytes).
// Global fixture: 0x006A8C6C (the list head, declared with globalPtr). The node list is six test blocks linked through +0x14; nodes have random +0/+4/+0x2B fields.
// Not driven: the ESI == 0 test after the second read of the head (the real callee never changes the global, so the mock must not either).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_CreateGeomClassInfoData.cpp"

namespace {
// cdecl, two stack arguments: __strcmpi(char* a, char* b). Returns zero about half of the time, else a non-zero full EAX.
uint32_t __cdecl StrcmpMock(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? (r | 2u) : 0u;
}
} // namespace

LAB_TEST(0x00422B70, 96, ZEngineDataBase_CreateGeomClassInfoData) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00422B70);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&StrcmpMock);
    cm.sites({0x00422BAE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t nodes[6][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 6; ++k) sc.add(nodes[k], sizeof nodes[k]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 6; ++k) lab::fill(c.rng, nodes[k], sizeof nodes[k]);
        for (int k = 0; k < 6; ++k) {
            const void* next = (k + 1 < 6 && c.rng.below(5) != 0) ? (const void*)nodes[k + 1] : nullptr;
            lab::putp(nodes[k], 0x14, next);
            if (c.rng.coin()) lab::put32(nodes[k], 0x4, 0u);            // node+4 == 0: the search runs
            if (c.rng.coin()) lab::put32(nodes[k], 0x2B, 0u);           // node+0x2B == 0: skipped
        }
        sc.globalPtr(0x006A8C6C, (i % 7 == 0) ? nullptr : (void*)nodes[0], 0);   // the head (null one case in seven: the entryEax path)
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_CreateGeomClassInfoData(self, k); });
    }
}
