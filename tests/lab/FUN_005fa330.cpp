// Differential test: FUN_005fa330 (0x005FA330): ++[[this+8]+0x8018]; EAX = [this+0x61]; [this+0x66] = [this+0x69] = 0 (bytes); [this+0x4D] = 0 (dword); a plain RET (reached through
// `jmp 0x005FA36B`, a bare `ret` inside the function). The owner object is a small block placed so that owner+0x8018 falls inside it (the pointer itself is never dereferenced elsewhere).
// The counter is driven through the wrap (0xFFFFFFFF). Full EAX and the post-state of both blocks are compared.
#include "lab.h"
#include "../../src/engine/FUN_005fa330.cpp"

LAB_TEST(0x005FA330, 60, FUN_005fa330) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FA330;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t ownerBlk[0x40];                     // owner+0x8010 .. owner+0x8050 (the counter at +0x8018 = ownerBlk+8)
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ownerBlk, sizeof ownerBlk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ownerBlk, sizeof ownerBlk);
        lab::putp(self, 8, (const void*)((uintptr_t)ownerBlk - 0x8010));
        if (c.rng.below(8) == 0) lab::put32(ownerBlk, 8, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fa330(self, nullptr); });
    }
}
