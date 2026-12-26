// Differential test: ZPianoWirePart_vf111 (0x00505020): byte[this+0x18]=byte[a+0x18]; dword[this+0x19]=dword[a+0x19]; tail call (E9 site 0x00505034) to 0x0043C870(this, a).
//   0x0043C870  __thiscall, one stack argument (RET 4 through its vtable slot-19 target); it overwrites EAX first (`mov eax,[ecx]`), so MockU32 (random full EAX) is exact.
//   `a` is a separate object, the same object, or an object overlapping this one by a few bytes (the byte store happens before the dword load), all inside one block.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZPianoWirePart_vf111.cpp"

LAB_TEST(0x00505020, 25, ZPianoWirePart_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00505020;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, uint32_t>::fn);
    cm.sites({0x00505034});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x100];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* self = blk + 0x40;
        uint8_t* a;
        switch (c.rng.below(4)) {
            case 0: a = self; break;
            case 1: a = self + (int)c.rng.below(9) - 4; break;                    // overlapping: the +0x18 byte / +0x19 dword ranges intersect
            case 2: a = self + (int)c.rng.below(0x31) - 0x18; break;
            default: a = blk + 0x90; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZPianoWirePart_vf111(self, nullptr, a); });
    }
}
