// Differential test: ZHM2MovementStand_GetLeanActive (0x0052A570, thiscall, no stack argument) against the original code. EAX = 0 or 1 (all of EAX: `xor eax,eax` / `mov eax,1`) compared in full.
// Paths: byte [this+0x368] non-zero -> 0; zero -> test of `ch & 0x60` of the dword [owner+0x440] (bits 13/14): neither, only bit 13, only bit 14, both, and the neighbouring bits 12 / 15
// alone (to catch a wrong mask). `this->[4]` points at a second block (the owner).
#include "lab.h"
#include "../../src/engine/ZHM2MovementStand_GetLeanActive.cpp"

LAB_TEST(0x0052A570, 33, ZHM2MovementStand_GetLeanActive) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0052A570;
    alignas(16) uint8_t self[0x400];
    alignas(16) uint8_t owner[0x500];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    static const uint32_t masks[] = {0x0000u, 0x2000u, 0x4000u, 0x6000u, 0x1000u, 0x8000u, 0x9000u, 0xFFFF9FFFu, 0xFFFFFFFFu, 0x0000FFFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(self, 4, owner);
        ((uint8_t*)self)[0x368] = (i % 3 == 0) ? 0 : (i % 3 == 1 ? (uint8_t)(1 + c.rng.below(255)) : 0);
        const uint32_t m = (i % 2 == 0) ? masks[(i / 2) % 10] : c.rng.u32();
        lab::put32(owner, 0x440, (i % 5 == 0) ? (m & ~0x6000u) : m);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2MovementStand_GetLeanActive(self, nullptr); });
    }
}
