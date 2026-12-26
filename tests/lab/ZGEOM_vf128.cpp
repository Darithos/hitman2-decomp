// Differential test: ZGEOM_vf128 (0x0043E930) against the original code.
//   0x0043E910  __thiscall (ECX = the sub-block), no stack argument, result ignored
//   0x004029D0  __cdecl free(p), the caller pops the argument; the result of the LAST call reaches EAX
// The first store (`blk->4->4 = 0`) can alias the fields the function reads next, which the test drives on purpose:
//   normal      blk->4 = C (separate block): sub = C, both frees run, EAX = the second free's result
//   C == blk    the store clears blk->4 itself: sub == 0, only the block is freed
//   C == this+0x18  the store clears this->0x1C: s == 0, nothing is freed, EAX = the first load of this->0x1C
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf128.cpp"

namespace {
uint32_t __cdecl FreeMock(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043E930, 67, ZGEOM_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043E930;
    lab::CallMocks cm;
    cm.mock(0x0043E910, (void*)&lab::MockU32<0x0043E910>::fn);
    cm.mock(0x004029D0, (void*)&FreeMock);
    cm.sites({0x0043E951, 0x0043E957, 0x0043E963});                               // call 0x43e910, free(sub), free(blk)
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t blk[0x20];
    alignas(16) uint8_t sub[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    sc.add(sub, sizeof sub);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, sub, sizeof sub);
        lab::putp(self, 0x1C, blk);
        switch (c.rng.below(6)) {
            case 0: lab::putp(blk, 4, blk); break;                                 // C == blk: the first store zeroes blk->4, so sub == 0
            case 1: lab::putp(blk, 4, self + 0x18); break;                         // C + 4 == this + 0x1C: the first store zeroes this->0x1C, so s == 0
            default: lab::putp(blk, 4, sub); break;                                // the normal case
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGEOM_vf128(self, nullptr); });
    }
}
