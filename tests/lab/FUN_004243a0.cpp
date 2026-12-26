// Differential test: FUN_004243a0 (0x004243A0, `mov eax,ecx ; mov [eax],0x63F570 ; mov [eax+0xCC],0 ; ret`) against the original code. A random 0xE0-byte object (the
// post-state compare shows both stores and that nothing else is written); EAX (= this) is compared in full.
// Size 19 checked against the exe bytes with capstone: the last instruction is the RET at 0x004243B2 (1 byte); 0x004243B3.. is padding / the next function.
#include "lab.h"
#include "../../src/engine/FUN_004243a0.cpp"

LAB_TEST(0x004243A0, 19, FUN_004243a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004243A0;
    alignas(16) uint8_t self[0xE0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_004243a0(self, nullptr); });
    }
}
