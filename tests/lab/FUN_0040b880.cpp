// Differential test: FUN_0040b880 (0x0040B880) against the original code (__thiscall, two arguments: a pointer to 4 key dwords and a value, RET 8). Slot 1 of this's vtable (2 stack arguments, RET 8)
// is a NAKED EAX pass-through mock: it logs ECX, both arguments and the EAX it was entered with (= the key just loaded), then returns that EAX unchanged / with only AL replaced / random. The key array
// has its first -1 at a random position 0..3 (or none: four calls). EAX is compared in full (-1 on the early exit, else the last slot-1 result).
#include "lab.h"
#include "../../src/engine/FUN_0040b880.cpp"

namespace {
uint32_t __cdecl M1_H(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(1, self, a[0], a[1]);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M1() {
    __asm lea edx, [esp + 4]
    __asm push edx
    __asm push eax
    __asm push ecx
    __asm call M1_H
    __asm add esp, 12
    __asm ret 8
}
}

LAB_TEST(0x0040B880, 47, FUN_0040b880) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t);
    const Fn original = (Fn)0x0040B880;
    lab::MockVT vt;
    vt.set(1, (void*)&M1);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint32_t keys[4];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(keys, sizeof keys);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        for (int k = 0; k < 4; ++k) {
            keys[k] = c.rng.u32();
            if (keys[k] == 0xFFFFFFFFu) keys[k] = 0;
        }
        const uint32_t stop = c.rng.below(6);                       // 0..3: the first -1 sits there; 4, 5: none
        if (stop < 4) keys[stop] = 0xFFFFFFFFu;
        if (c.rng.below(6) == 0) keys[c.rng.below(4)] = 0xFFFFFFFFu;
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, keys, a2); }, [&] { return h2::impl::FUN_0040b880(self, nullptr, keys, a2); });
    }
}
