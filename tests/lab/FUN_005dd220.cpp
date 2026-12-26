// Differential test: FUN_005dd220 (0x005DD220, __thiscall, one stack argument, RET 4): [this] = owner ; [this+8] = 0 ; [this+4] = [owner+8] (read AFTER the two stores) ; EAX = this.
// Driven with a separate owner block and with owner == this / owner overlapping this (the order of the stores and the load then matters). The full EAX and all stored bytes are compared.
#include "lab.h"
#include "../../src/engine/FUN_005dd220.cpp"

LAB_TEST(0x005DD220, 24, FUN_005dd220) {
    typedef void*(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005DD220;
    alignas(16) uint8_t blk[0x40];
    alignas(16) uint8_t own[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.add(own, sizeof own);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, own, sizeof own);
        uint8_t* self = blk + 0x10;
        void* owner;
        switch (c.rng.below(5)) {
            case 0: owner = self; break;                 // owner == this: [owner+8] was just zeroed
            case 1: owner = self - 8; break;             // [owner+8] = [this+0]
            case 2: owner = self - 4; break;             // [owner+8] = [this+4]
            case 3: owner = self + 4; break;             // [owner+8] = [this+12]
            default: owner = own; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, owner); }, [&] { return h2::impl::FUN_005dd220(self, nullptr, owner); });
    }
}
