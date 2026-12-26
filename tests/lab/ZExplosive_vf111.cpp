// Differential test: ZExplosive_vf111 (0x00504500) against the original code.
//   Tail call `jmp 0x0043C870` (E9 site 0x00504576): __thiscall (ECX = this), one stack argument (src), the callee ends in a virtual jump whose final target (0x0043BEA0) is RET 4.
//   The callee is mocked; it logs ECX and the argument, pops 4 bytes and returns a full random EAX, which must be the EAX of the function.
//   Source and destination: (a) two separate blocks, (b) the same object (src == this: the dword +0x32 copy is skipped), (c) overlapping objects at a small distance in ONE block, so
//   the order of the loads and stores matters (the post-state of the block is compared byte for byte).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZExplosive_vf111.cpp"

LAB_TEST(0x00504500, 123, ZExplosive_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00504500;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, void*>::fn);
    cm.sites({0x00504576});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blkA[0x100];
    alignas(16) uint8_t blkB[0x100];
    lab::Scene sc;
    sc.add(blkA, sizeof blkA);
    sc.add(blkB, sizeof blkB);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blkA, sizeof blkA);
        lab::fill(c.rng, blkB, sizeof blkB);
        uint8_t* self = blkA + 0x40;
        uint8_t* src = blkB + 0x40;
        switch (c.rng.below(5)) {
            case 0: src = self; break;                                              // same object
            case 1: src = self + 1 + c.rng.below(0x30); break;                      // overlapping, src after this
            case 2: src = self - 1 - c.rng.below(0x30); break;                      // overlapping, src before this
            default: break;                                                         // separate blocks
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZExplosive_vf111(self, nullptr, src); });
    }
}
