// Differential test: FUN_00429c90 (0x00429C90, __thiscall, three stack arguments (bucket, key, remove flag; only its low byte is read), RET 12) against the original code.
// The table pointer sits at the odd offset this+0x1D; each bucket slot points at a chain of 16-byte nodes (3 entries + next). Random chains of 0..3 nodes whose entries are mostly 0
// or small keys (so that keys are found at every index, removal shifts entries across nodes and the last node becomes empty with and without a predecessor). 0x005C1C00 (the node
// free: __thiscall, ECX = this+4, one stack argument, RET 4) is mocked at both sites. Return value (1 / 0) and every block (nodes, slots, this) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429c90.cpp"

LAB_TEST(0x00429C90, 266, FUN_00429c90) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00429C90;
    lab::CallMocks cm;
    cm.mock(0x005C1C00, (void*)&lab::MockU32<0x005C1C00, uint32_t>::fn);
    cm.sites({0x00429D71, 0x00429D8B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint32_t slots[4];
    alignas(16) uint32_t pool[12][4];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(slots, sizeof slots);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x1D, (uint32_t)(uintptr_t)slots);
        memset(pool, 0, sizeof pool);
        unsigned used = 0;
        const unsigned zeroPct = 40 + c.rng.below(50);
        for (int s = 0; s < 4; ++s) {
            const unsigned len = c.rng.below(4);
            uint32_t* prevNode = nullptr;
            slots[s] = 0;
            for (unsigned n = 0; n < len && used < 12; ++n) {
                uint32_t* node = pool[used++];
                for (int e = 0; e < 3; ++e) node[e] = c.rng.below(100) < zeroPct ? 0u : 1u + c.rng.below(5);
                node[3] = 0;
                if (prevNode) prevNode[3] = (uint32_t)(uintptr_t)node; else slots[s] = (uint32_t)(uintptr_t)node;
                prevNode = node;
            }
        }
        const uint32_t bucket = c.rng.below(4);
        const uint32_t key = c.rng.below(8) == 0 ? 0u : 1u + c.rng.below(6);
        uint32_t flag = c.rng.u32();
        if (c.rng.below(3) == 0) flag &= 0xFFFFFF00u;
        else if ((flag & 0xFF) == 0) flag |= 1;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, bucket, key, flag); }, [&] { return h2::impl::FUN_00429c90(self, nullptr, bucket, key, flag); });
    }
}
