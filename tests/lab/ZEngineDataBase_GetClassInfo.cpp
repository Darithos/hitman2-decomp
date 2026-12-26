// Differential test: ZEngineDataBase_GetClassInfo (0x00422BD0) against the original code. Global fixture: 0x006A8C6C holds a POINTER to the head of a chain of mock nodes
// (Scene::globalPtr); the chain length (0 = null head), the +4 field, the unaligned id at +0x23 and the +0x14 links are driven per case.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_GetClassInfo.cpp"

LAB_TEST(0x00422BD0, 40, ZEngineDataBase_GetClassInfo) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00422BD0;
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t nodes[8][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, nodes, sizeof nodes);
        const uint32_t len = c.rng.below(8);                        // 0 = null head, 1..7 nodes
        const uint32_t id = c.rng.u32();
        for (uint32_t n = 0; n < 8; ++n) {
            lab::putp(nodes[n], 0x14, n + 1 < len ? (void*)nodes[n + 1] : nullptr);
            if (c.rng.below(3) != 0) lab::put32(nodes[n], 0x04, 0);          // the +4 field gates the comparison
            const uint32_t pick = c.rng.below(4);                              // the id at +0x23 (unaligned): the wanted one, a near miss, random
            const uint32_t v = pick == 0 ? id : pick == 1 ? id ^ (1u << c.rng.below(32)) : c.rng.u32();
            memcpy(nodes[n] + 0x23, &v, 4);
        }
        sc.globalPtr(0x006A8C6C, len ? (void*)nodes[0] : nullptr, 0);       // the nodes are already a region
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZEngineDataBase_GetClassInfo(self, nullptr, id); });
    }
}
