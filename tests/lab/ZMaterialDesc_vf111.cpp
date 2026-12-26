// Differential test: ZMaterialDesc_vf111 (0x004458E0) against the original code: copies 10 dwords from `src` into `this` when *(*(src+0xC)+0x23) == 0x2000F0, then `jmp 0x0043C870`
// (tail call, E9 site 0x00445930).
//   0x0043C870 is mocked (the jmp site is rewritten to the mock): __thiscall, ECX = this (unchanged), 1 stack argument (src). The mock logs ECX and the argument and returns a random
//   full EAX that must come back unchanged (all 32 bits compared). The post-state compares the whole `this`/`src` memory, so the copy (which fields, which order) is checked.
//   Cases: separate objects; type id equal / one bit off / random / the id straddling the end of the descriptor block; `this` overlapping `src` inside ONE block (the interleaving of the
//   original's reads and writes then shows in the memory).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMaterialDesc_vf111.cpp"

LAB_TEST(0x004458E0, 85, ZMaterialDesc_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004458E0;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, uint32_t>::fn);
    cm.sites({0x00445930});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t src[0x60];
    alignas(16) uint8_t desc[0x30];
    alignas(16) uint8_t big[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sc.add(desc, sizeof desc);
    sc.add(big, sizeof big);
    static const uint32_t kType[] = {0x002000F0u, 0x002000F1u, 0x002000F0u ^ 0x80000000u, 0x00200070u, 0u, 0xFFFFFFFFu};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, desc, sizeof desc);
        lab::fill(c.rng, big, sizeof big);
        const uint32_t t = (i % 3 == 0) ? kType[c.rng.u32() % 6] : (i % 3 == 1 ? 0x002000F0u : c.rng.u32());
        void* s = self;
        void* a = src;
        if (i % 5 == 4) {
            // one block: this at big+0x10, src at big+0x10+k (k = 0 means this == src)
            static const uint32_t kOff[] = {0, 4, 8, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x3c, 0x40, 0x68, 0x70};
            s = big + 0x10;
            a = big + 0x10 + kOff[c.rng.u32() % (sizeof kOff / sizeof kOff[0])];
            lab::put32(desc, 0x23, t);
            lab::putp(a, 0xc, desc);
        } else {
            lab::put32(desc, 0x23, t);
            lab::putp(src, 0xc, desc);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s, a); }, [&] { return h2::impl::ZMaterialDesc_vf111(s, nullptr, a); });
    }
}
