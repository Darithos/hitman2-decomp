// Differential test: ZEngineDataBase_IsDerivedFrom (0x0041FDB0) against the original code. Lab v2: the direct call 0x00422BD0 (GetClassInfo: __stdcall, one
// stack arg, it reads a global list and not ECX) is mocked and returns the head of a test-built class-info chain. The FULL EAX is compared: the "found"
// path leaves (classInfoPointer & 0xFFFFFF00) | 1 in EAX (only AL is set by the original), the "not found" path exactly 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_IsDerivedFrom.cpp"

namespace {
uint32_t g_head = 0;
uint32_t __stdcall IsDerivedFrom_GetClassInfoMock(uint32_t id) {
    lab::rec(0x00422BD0, nullptr, id);
    return g_head;
}
}

LAB_TEST(0x0041FDB0, 40, ZEngineDataBase_IsDerivedFrom) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);       // RET 8; EAX = see the header of the reimplementation
    const Fn original = (Fn)0x0041FDB0;
    lab::CallMocks cm;
    cm.mock(0x00422BD0, (void*)&IsDerivedFrom_GetClassInfoMock);
    cm.sites({0x0041FDB5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t node[6][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    static const uint32_t ids[] = {0, 1, 2, 0x100, 0x10000, 0x01000000, 0xFFFFFFFFu};
    const unsigned nIds = sizeof ids / sizeof ids[0];
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        for (int k = 0; k < 6; ++k) {
            lab::put32(node[k], 0x23, ids[c.rng.below(nIds)]);                              // class id at the unaligned +0x23
            const unsigned skip = 1 + c.rng.below(2);
            const bool cut = (k + skip >= 6) || c.rng.below(5) == 0;                          // the chain only goes forward: it always ends
            lab::put32(node[k], 0xC, cut ? 0u : (uint32_t)(uintptr_t)node[k + skip]);        // parent pointer
        }
        g_head = (c.rng.below(6) == 0) ? 0u : (uint32_t)(uintptr_t)node[c.rng.below(6)];
        const uint32_t classId = c.rng.u32();
        const uint32_t baseId = (c.rng.below(6) == 0) ? c.rng.u32() : ids[c.rng.below(nIds)];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, classId, baseId); },
                  [&] { return h2::impl::ZEngineDataBase_IsDerivedFrom(self, nullptr, classId, baseId); });
    }
}
